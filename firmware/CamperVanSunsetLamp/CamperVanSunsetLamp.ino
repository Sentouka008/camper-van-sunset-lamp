// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sentouka008
//
// Camper Van Sunset Lamp: Arduino Nano + WS2812B ring (35 LEDs) + one key switch
// Library: FastLED (Arduino IDE > Library Manager)
//
// Ring 5V -> Nano 5V | Ring GND -> Nano GND | Ring DIN -> D6 | Switch: D2 and GND
//
// 1 click  = next mode          2 clicks = brightness (3 levels)
// 3 clicks = sleep timer on/off (2 blinks = on, 1 blink = off)
// hold     = off/on             While the lamp is off, any click turns it on.
//
// Set the top: hold the switch while plugging in USB, then release.
// Click = move the dot by one LED, hold = save.
#include <FastLED.h>
#include <EEPROM.h>

// ---------- Settings ----------
#define LED_PIN     6
#define SWITCH_PIN  2
#define NUM_LEDS      35
#define MAX_MA      400    // ring is powered through the Nano: do not increase!
#define TOP_LED        0      // topmost LED, used until one is saved in setup mode
const uint8_t  LEVELS[3]      = { 50, 110, 200 };   // brightness levels, 0-255
const uint32_t TIMER_MS       = 30UL * 60UL * 1000UL;  // sleep timer: 30 minutes
const uint16_t SUNRISE_MS     = 3500;
const uint16_t SUNSET_MS   = 2500;
const uint16_t FADE_MS      = 900;
const bool     AUTO_CYCLE   = false;              // true = modes change automatically
const uint32_t CYCLE_MS     = 5UL * 60UL * 1000UL;
// -----------------------------------

const uint8_t NUM_MODES = 7;
CRGB leds[NUM_LEDS];     // output
CRGB frame[NUM_LEDS];     // current effect
CRGB oldFrame[NUM_LEDS];      // last frame of the previous mode
uint8_t height[NUM_LEDS]; // 0 = bottom, 255 = top
uint8_t ember[NUM_LEDS];
uint8_t star[NUM_LEDS];

uint8_t  mode = 0, level = 1;
bool     isOn = true;
uint16_t sun = 0;            // 0 = set, 1000 = fully risen
uint32_t fadeStart = 0;
bool     fading = false;
bool     timerOn = false;
uint32_t timerStart = 0;
uint8_t  blinks = 0;
uint32_t blinkStart = 0;
uint32_t lastChange = 0;

DEFINE_GRADIENT_PALETTE(dusk_gp) {
    0, 255, 150,  20,
   70, 255,  70,   0,
  130, 255,  20,  30,
  185, 130,   0,  90,
  255, 255, 150,  20 };
CRGBPalette16 dusk = dusk_gp;

DEFINE_GRADIENT_PALETTE(aurora_gp) {
    0,   0,  20,  10,
   80,   0, 190,  50,
  140,   0, 150, 110,
  200,  70,   0, 150,
  255,   0,  30,  40 };
CRGBPalette16 aurora = aurora_gp;

// Colour mix: 0 = a, 255 = b (always moves by at least one step)
uint8_t mix8(uint8_t a, uint8_t b, uint8_t amount) {
  if (a == b || amount == 0) return a;
  int16_t d = (int32_t)((int16_t)b - a) * amount / 255;
  if (d == 0) d = b > a ? 1 : -1;
  return a + d;
}
CRGB mix(const CRGB &a, const CRGB &b, uint8_t amount) {
  return CRGB(mix8(a.r, b.r, amount), mix8(a.g, b.g, amount), mix8(a.b, b.b, amount));
}

// ---------- Effects ----------
void sunset() {
  uint8_t time = millis() / 250;
  for (uint8_t i = 0; i < NUM_LEDS; i++)
    frame[i] = ColorFromPalette(dusk, time + scale8(255 - height[i], 60));
}

void campfire() {
  EVERY_N_MILLISECONDS(45) {
    for (uint8_t i = 0; i < NUM_LEDS; i++)
      ember[i] = lerp8by8(ember[i], random8(70, 255), 70);
  }
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    frame[i] = CRGB(255, 75, 5);
    frame[i].nscale8(ember[i]);
  }
}

void nightLight() { fill_solid(frame, NUM_LEDS, CRGB(110, 50, 10)); }

void christmas() {
  uint8_t offset = (millis() / 600) % 3;
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    uint8_t f = ((i / 3) + offset) % 3;
    CRGB target = f == 0 ? CRGB(220, 0, 0) : f == 1 ? CRGB(0, 140, 10) : CRGB(230, 120, 10);
    frame[i] = mix(frame[i], target, 25);
  }
}

void roadTrip() {
  fadeToBlackBy(frame, NUM_LEDS, 14);
  uint8_t pos = (millis() / 70) % NUM_LEDS;
  frame[pos] = CRGB(255, 140, 30);
  frame[(pos + NUM_LEDS / 2) % NUM_LEDS] = CRGB(0, 110, 150);
}

void northernLights() {
  uint16_t time = millis() / 12;
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    uint8_t w = (uint16_t)i * 256 / NUM_LEDS;            // sample on a circle so there is no seam
    uint16_t x = (uint16_t)cos8(w) * 2, y = (uint16_t)sin8(w) * 2;
    uint8_t hue = inoise8(x, y, time);
    uint8_t bright  = inoise8(x + 5000, y, time * 2);
    frame[i] = ColorFromPalette(aurora, qsub8(hue, 40) + scale8(hue, 60));
    frame[i].nscale8(qadd8(bright, 50));
  }
}

void moonlight() {
  EVERY_N_MILLISECONDS(350) {
    if (random8() < 150) star[random8(NUM_LEDS)] = 255;
  }
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    star[i] = scale8(star[i], 245);
    frame[i] = CRGB(5, 12, 48);
    frame[i] += CRGB(scale8(star[i], 200), scale8(star[i], 200), scale8(star[i], 180));
  }
}

void renderEffect() {
  switch (mode) {
    case 0: sunset(); break;
    case 1: campfire();      break;
    case 2: nightLight();      break;
    case 3: christmas();     break;
    case 4: roadTrip();        break;
    case 5: northernLights();      break;
    case 6: moonlight();       break;
  }
}

// ---------- Actions ----------
void nextMode() {
  memcpy(oldFrame, frame, sizeof(oldFrame));
  fading = true;
  fadeStart = lastChange = millis();
  mode = (mode + 1) % NUM_MODES;
  EEPROM.update(0, mode);
}

void nextLevel() {
  level = (level + 1) % 3;
  EEPROM.update(1, level);
}

void toggleTimer() {
  timerOn = !timerOn;
  timerStart = blinkStart = millis();
  blinks = timerOn ? 2 : 1;
}

void setPower(bool on) {
  isOn = on;
  timerOn = false;
  blinks = 0;
}

void readSwitch() {
  static bool stable = HIGH, raw = HIGH, longDone = false;
  static uint32_t edge = 0, pressedAt = 0, releasedAt = 0;
  static uint8_t clicks = 0;
  uint32_t now = millis();
  bool pin = digitalRead(SWITCH_PIN);
  if (pin != raw) { raw = pin; edge = now; }
  if (now - edge > 25 && raw != stable) {
    stable = raw;
    if (stable == LOW) { pressedAt = now; longDone = false; }
    else if (!longDone) { clicks++; releasedAt = now; }
  }
  if (stable == LOW && !longDone && now - pressedAt > 800) {
    longDone = true;
    clicks = 0;
    setPower(!isOn);
  }
  if (clicks && stable == HIGH && now - releasedAt > 350) {
    if (!isOn)              setPower(true);
    else if (clicks == 1) nextMode();
    else if (clicks == 2) nextLevel();
    else                  toggleTimer();
    clicks = 0;
  }
}

// ---------- Compose frame ----------
void renderFrame(uint16_t dt) {
  // let the sun rise or set
  static uint32_t remainder_ = 0;
  if (isOn && sun < 1000) {
    remainder_ += (uint32_t)dt * 1000;
    sun = min((uint32_t)1000, sun + remainder_ / SUNRISE_MS);
    remainder_ %= SUNRISE_MS;
  } else if (!isOn && sun > 0) {
    remainder_ += (uint32_t)dt * 1000;
    uint32_t step = remainder_ / SUNSET_MS;
    remainder_ %= SUNSET_MS;
    sun = step >= sun ? 0 : sun - step;
  }

  renderEffect();
  memcpy(leds, frame, sizeof(leds));

  if (fading) {
    uint32_t t = millis() - fadeStart;
    if (t >= FADE_MS) fading = false;
    else {
      uint8_t amount = t * 255 / FADE_MS;
      for (uint8_t i = 0; i < NUM_LEDS; i++) leds[i] = mix(oldFrame[i], frame[i], amount);
    }
  }

  if (sun < 1000) {
    int16_t horizon = (uint32_t)sun * 319 / 1000;
    uint8_t redGlow = 255 - (uint32_t)sun * 255 / 1000;   // reddish near the horizon
    for (uint8_t i = 0; i < NUM_LEDS; i++) {
      int16_t m = constrain((horizon - (int16_t)height[i]) * 4, 0, 255);
      leds[i] = mix(leds[i], CRGB(255, 50, 0), redGlow);
      leds[i].nscale8(m);
    }
  }

  uint8_t bright = LEVELS[level];
  if (timerOn) {
    uint32_t t = millis() - timerStart;
    if (t >= TIMER_MS) { setPower(false); sun = 0; FastLED.clear(); }
    else bright = max((uint8_t)3, (uint8_t)(bright - (uint32_t)bright * (t / 1000) / (TIMER_MS / 1000)));
  }
  if (blinks) {                     // timer confirmation
    uint32_t t = millis() - blinkStart;
    if (t / 500 >= blinks) blinks = 0;
    else if (t % 500 < 250) bright = 0;
  }
  FastLED.setBrightness(bright);
  FastLED.show();
}

void computeHeight(uint8_t top) {
  for (uint8_t i = 0; i < NUM_LEDS; i++)
    height[i] = cos8((uint16_t)((i + NUM_LEDS - top) % NUM_LEDS) * 256 / NUM_LEDS);
}

// Setup mode: choose the topmost LED with the switch
uint8_t chooseTop(uint8_t top) {
  FastLED.setBrightness(60);
  while (true) {
    FastLED.clear();
    leds[top] = CRGB::White;
    FastLED.show();
    while (digitalRead(SWITCH_PIN) == LOW) delay(10);    // wait for release
    delay(40);
    while (digitalRead(SWITCH_PIN) == HIGH) delay(10);   // wait for press
    delay(40);
    uint32_t start = millis();
    while (digitalRead(SWITCH_PIN) == LOW && millis() - start < 800) delay(10);
    if (millis() - start >= 800) break;
    top = (top + 1) % NUM_LEDS;
  }
  EEPROM.update(2, top);
  for (uint8_t i = 0; i < 4; i++) {                      // 2x green = saved
    fill_solid(leds, NUM_LEDS, i % 2 ? CRGB::Black : CRGB::Green);
    FastLED.show();
    delay(250);
  }
  while (digitalRead(SWITCH_PIN) == LOW) delay(10);
  delay(40);
  return top;
}

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, MAX_MA);
  FastLED.setDither(DISABLE_DITHER);     // no flicker at low brightness
  mode = EEPROM.read(0);
  level = EEPROM.read(1);
  if (mode >= NUM_MODES) mode = 0;
  if (level > 2) level = 1;
  uint8_t top = EEPROM.read(2);
  if (top >= NUM_LEDS) top = TOP_LED;
  delay(50);
  if (digitalRead(SWITCH_PIN) == LOW) top = chooseTop(top);
  computeHeight(top);
  random16_add_entropy(analogRead(A0));
}

void loop() {
  static uint32_t lastFrame = 0;
  readSwitch();
  uint32_t now = millis();
  if (AUTO_CYCLE && isOn && now - lastChange > CYCLE_MS) nextMode();
  if (now - lastFrame >= 16) {
    uint16_t dt = now - lastFrame;
    lastFrame = now;
    renderFrame(dt);
  }
}
