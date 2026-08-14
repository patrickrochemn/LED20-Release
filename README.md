# LED20

LED20 is a community-oriented smart tabletop project for tabletop role-playing
games. It combines addressable LED lighting, microcontroller firmware, and a
desktop control application to add ambient effects and game-state displays to a
custom gaming table.

The project began as a personal table build and is now being prepared as a
maintainable public project for people who want to study, adapt, or build their
own system.

> **Release status:** active prototype. The Java software and Arduino firmware
> are licensed under Apache-2.0. Documentation, media, and future hardware design
> files have separate or pending terms as described in [`LICENSE`](LICENSE).

## What is here

- `Arduino/DnDTableOverhaulNanoTest/` — reference Arduino Nano 33 IoT firmware
- `GUI/` — Java 17 desktop controller for serial-connected firmware
- `GUI/src/main/resources/campaignPresets.json` — example campaign presets

The Nano test sketch documents its serial protocol in
[`Arduino/DnDTableOverhaulNanoTest/README.md`](Arduino/DnDTableOverhaulNanoTest/README.md).

## Current capabilities

- Select a connected serial device from the desktop controller
- Run ambient LED effects
- Switch into and out of combat display mode
- Display per-player health, temporary/overheal state, and death saves
- Support multiple table/player layouts
- Run the current effect and combat-display set on the Nano 33 IoT

The Arduino Nano 33 IoT is the reference development target. Hardware behavior
is still being validated. There is no supported consumer product or
crowdfunding campaign associated with this repository.

## Development setup

### Desktop controller

Requirements:

- Java Development Kit 17
- Maven 3

From the `GUI` directory:

```text
mvn clean package
java -jar target/gui-1.0.0.jar
```

The controller expects a compatible Arduino-family board over a serial
connection. Port names and hardware assignments vary by computer.

### Firmware

1. Install the Arduino IDE or Arduino CLI.
2. Install the `arduino:samd` board package.
3. Install FastLED. Version 3.10.3 is the current known-good version.
4. Open `Arduino/DnDTableOverhaulNanoTest/DnDTableOverhaulNanoTest.ino`.
5. Review its pin, LED-count, brightness, and player-layout constants before
   uploading.

Arduino CLI users can compile the reference firmware with:

```text
arduino-cli core install arduino:samd
arduino-cli lib install FastLED@3.10.3
arduino-cli compile --fqbn arduino:samd:nano_33_iot Arduino/DnDTableOverhaulNanoTest
```

## Safety

Large addressable-LED installations can draw substantial current. Read the
[electrical and soldering safety guide](docs/ELECTRICAL_SAFETY.md) before
assembling or powering the table. Do not power a full table-length strip through
the Nano 33 IoT or a computer USB port.

## Project documentation

- [Roadmap](ROADMAP.md)
- [Contributing](CONTRIBUTING.md)
- [Electrical and soldering safety](docs/ELECTRICAL_SAFETY.md)
- [Roll20 integration research](docs/ROLL20_INTEGRATION.md)
- [Third-party notices](THIRD_PARTY_NOTICES.md)

## Naming and third-party services

LED20 is an independent project. Dungeons & Dragons, Roll20, Arduino, FastLED,
and other names referenced by the project belong to their respective
owners. References identify compatibility or historical integrations and do not
imply endorsement.

## License

The Java software and Arduino firmware are licensed under the
[Apache License 2.0](LICENSE). Documentation, media, and future hardware design
files are outside that software-license grant unless explicitly marked.
