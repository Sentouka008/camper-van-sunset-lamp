# Camper Van Sunset Lamp

A 3D-printed lamp with a camper van silhouette in front of a glowing sunset. An Arduino Nano drives a WS2812B LED ring, one key switch controls everything. Switch it on and the sun rises from bottom to top.

![The lamp in sunset mode](docs/photo_front.jpg)

**[Project page](https://sentouka008.github.io/camper-van-sunset-lamp/)** · **[MakerWorld](https://makerworld.com/models/3874719-camper-van-sunset-lamp)** · [Deutsche Anleitung](README.de.md)

![Sunrise when switched on](docs/sunrise.gif)

![Four of the seven light modes: sunset, dusk, northern lights, moonlight](docs/light_modes.jpg)

## Controls

| Switch | Function |
|---|---|
| 1 click | next mode |
| 2 clicks | brightness (3 levels) |
| 3 clicks | 30 min sleep timer (2 blinks = on, 1 blink = off) |
| hold | sun sets / rises |

Modes: sunset, campfire, night light, christmas, road trip, northern lights, moonlight. Mode and brightness are stored in EEPROM.

## Parts

| Qty | Part |
|---|---|
| 1 | Arduino Nano (ATmega328P, 5 V) |
| 1 | WS2812B ring, 35 LEDs, 96 mm outer / 78 mm inner diameter |
| 1 | MX-style key switch + keycap |
| 3 | M3x8 screws |
| 1 | USB cable for the Nano; the plug must fit through 14 x 11 mm |
| 1 | small cable tie, some wire, double-sided tape |

## Wiring

| Nano | Connect to |
|---|---|
| 5V | ring 5V |
| GND | ring GND, switch pin 2 |
| D6 | ring DIN |
| D2 | switch pin 1 |

![Schematic](docs/schematic.png)

The ring is powered through the Nano, so the sketch limits the current to about 400 mA. **Do not raise `MAX_MA`** unless you feed the ring from its own 5 V supply.

## Printing

0.2 mm layers, no supports. The STL files are already oriented. Bambu Studio users can open the ready-made project `hardware/stl/Camper_Van_Sunset_Lamp.3mf`.

| File | Colour | Notes |
|---|---|---|
| `1_Front` | matte black | visible side down |
| `2_Diffuser` | white | 100 % infill, hills up |
| `3_Ring_Carrier` | white | groove up |
| `4_Housing` | black or any opaque colour | 4 walls for light colours |

Every part is a single colour, no multi-material system needed. Print the ring carrier first and check that your ring fits.

## Firmware

1. Install **FastLED** from the Arduino Library Manager.
2. Open `firmware/CamperVanSunsetLamp/CamperVanSunsetLamp.ino`.
3. Select *Arduino Nano* and upload. If that fails, try *ATmega328P (Old Bootloader)*.

- Sunrise is tilted: hold the switch while plugging in USB, then release. Click until the white dot is at the very top, hold to save (2 green blinks).
- Red and green are swapped: change `GRB` to `RGB`.

## Assembly

1. Solder wires to the ring, the switch and the Nano. Plug-in jumper wires are too tall.
2. Clip the switch into the back of the housing.
3. Feed the USB cable through the side opening, secure it with the cable tie, fix the Nano to the floor with double-sided tape.
4. Lay the ring in the carrier, pass the wires through a window, screw the carrier onto the three posts.
5. Press the diffuser into the front from the back, hills facing the front, until it clicks over the 3 small snaps. No glue needed.
6. Test, then push the front onto the housing until it clicks. It pulls off again for repairs.

| Back with the switch | Inside: LED ring in its carrier |
|---|---|
| ![Back](docs/photo_back.jpg) | ![Inside](docs/photo_inside.jpg) |

## Customising

`hardware/cad` holds the parametric SolidCraft file and a STEP export. Parameters: `groove_outer`, `groove_inner` (LED ring), `switch_cut` (switch), `inner_d` (front fit).

## License

- Firmware: [MIT](LICENSE). Uses [FastLED](https://github.com/FastLED/FastLED) (MIT).
- 3D models and schematics: [CC BY-NC-SA 4.0](hardware/LICENSE.md)

Designed by **Sentouka008** with AI assistance (CAD, firmware, documentation). The van is a stylised classic camper silhouette. This project is not affiliated with or endorsed by any vehicle manufacturer.
