# Camper Van Sunset Lamp

Eine 3D-gedruckte Lampe: vorne die Silhouette eines Campers, dahinter ein leuchtender Sonnenuntergang. Ein Arduino Nano steuert einen WS2812B-LED-Ring, bedient wird alles mit einem Taster. Beim Einschalten geht die Sonne von unten nach oben auf.

![Die Lampe im Modus Sonnenuntergang](docs/photo_front.jpg)

**[Projektseite](https://sentouka008.github.io/camper-van-sunset-lamp/)** · **[MakerWorld](https://makerworld.com/models/3874719-camper-van-sunset-lamp)** · [English version](README.md)

![Sonnenaufgang beim Einschalten](docs/sunrise.gif)

![Vier der sieben Lichtmodi: Sonnenuntergang, Abendrot, Polarlicht, Mondnacht](docs/light_modes.jpg)

## Bedienung

| Taster | Funktion |
|---|---|
| 1× kurz | nächster Modus |
| 2× kurz | Helligkeit (3 Stufen) |
| 3× kurz | Einschlaf-Timer 30 min (2× Blinken = an, 1× = aus) |
| lang | Sonne geht unter / auf |

Modi: Sonnenuntergang, Lagerfeuer, Nachtlicht, Weihnachten, Roadtrip, Polarlicht, Mondnacht. Modus und Helligkeit bleiben gespeichert.

## Teile

| Anzahl | Teil |
|---|---|
| 1 | Arduino Nano (ATmega328P, 5 V) |
| 1 | WS2812B-Ring, 35 LEDs, 96 mm außen / 78 mm innen |
| 1 | MX-Taster mit Tastenkappe |
| 3 | Schrauben M3×8 |
| 1 | USB-Kabel für den Nano, Stecker muss durch 14 × 11 mm passen |
| 1 | kleiner Kabelbinder, etwas Litze, doppelseitiges Klebeband |

## Verkabelung

| Nano | geht an |
|---|---|
| 5V | Ring 5V |
| GND | Ring GND und Taster Pin 2 |
| D6 | Ring DIN |
| D2 | Taster Pin 1 |

![Schaltplan](docs/schematic.png)

Der Ring wird über den Nano versorgt, deshalb begrenzt der Sketch den Strom auf ca. 400 mA. **`MAX_MA` nicht erhöhen**, außer der Ring bekommt ein eigenes 5-V-Netzteil.

## Drucken

0,2 mm Schichthöhe, ohne Stützen. Die STL-Dateien liegen schon richtig. Mit Bambu Studio kannst du direkt das fertige Projekt `hardware/stl/Camper_Van_Sunset_Lamp.3mf` öffnen.

| Datei | Farbe | Hinweis |
|---|---|---|
| `1_Front` | Schwarz matt | Sichtseite nach unten |
| `2_Diffuser` | Weiß | 100 % Infill, Berge nach oben |
| `3_Ring_Carrier` | Weiß | Nut nach oben |
| `4_Housing` | Schwarz oder blickdicht | bei hellen Farben 4 Wände |

Jedes Teil ist einfarbig. Druck zuerst den Ringträger und prüfe, ob dein Ring passt.

## Programm

1. **FastLED** über den Bibliotheksverwalter der Arduino IDE installieren.
2. `firmware/CamperVanSunsetLamp/CamperVanSunsetLamp.ino` öffnen.
3. *Arduino Nano* wählen und hochladen. Bei einem Fehler *ATmega328P (Old Bootloader)* nehmen.

- Sonne geht schief auf: Taster gedrückt halten, USB einstecken, loslassen. Klicken, bis der weiße Punkt ganz oben sitzt, dann lang drücken zum Speichern (2× grün).
- Rot und Grün vertauscht: `GRB` in `RGB` ändern.

## Zusammenbau

1. Litzen an Ring, Taster und Nano löten. Steckbare Jumper-Kabel sind zu hoch.
2. Taster von hinten in die Rückwand klicken.
3. USB-Kabel durch die seitliche Öffnung führen, mit dem Kabelbinder sichern, Nano mit doppelseitigem Klebeband auf den Boden kleben.
4. Ring in den Träger legen, Kabel durch ein Fenster führen, Träger auf die drei Dome schrauben.
5. Diffusor von hinten in die Front drücken, Berge zur Front, bis er über die 3 kleinen Rastnasen klickt. Kleber ist nicht nötig.
6. Testen, dann die Front aufdrücken, bis sie einrastet. Zum Basteln lässt sie sich wieder abziehen.

| Rückseite mit Taster | Innen: LED-Ring im Träger |
|---|---|
| ![Rückseite](docs/photo_back.jpg) | ![Innen](docs/photo_inside.jpg) |

## Lizenz

- Programm: [MIT](LICENSE). Nutzt [FastLED](https://github.com/FastLED/FastLED) (MIT).
- 3D-Modelle und Schaltplan: [CC BY-NC-SA 4.0](hardware/LICENSE.md)

Entworfen von **Sentouka008** mit KI-Unterstützung (CAD, Programm, Doku). Der Camper ist eine stilisierte, klassische Camper-Silhouette. Das Projekt steht in keiner Verbindung zu einem Fahrzeughersteller.
