# Third-Party Notices

LED20 relies on the projects below. They are not relicensed by the LED20
Apache-2.0 grant. Their own licenses and notices continue to apply.

## Java dependencies

The Maven build downloads these dependencies; their source or standalone JARs
are not stored in this repository.

| Component | Version | License used by LED20 | Project |
| --- | --- | --- | --- |
| JSON.simple | 1.1.1 | Apache License 2.0 | <https://code.google.com/archive/p/json-simple/> |
| jSerialComm | 2.10.3 | Apache License 2.0 | <https://fazecast.github.io/jSerialComm/> |
| FlatLaf | 1.6 | Apache License 2.0 | <https://www.formdev.com/flatlaf/> |

jSerialComm publishes both GNU LGPL v3 and Apache-2.0 licensing options. LED20
uses it under Apache-2.0.

## Firmware dependencies

The firmware build downloads or separately installs these components; their
source is not stored in this repository.

| Component | Tested version | License | Project |
| --- | --- | --- | --- |
| FastLED | 3.10.3 | MIT | <https://fastled.io/> |
| Arduino SAMD Boards core | 1.8.14 | GNU LGPL v2.1 | <https://github.com/arduino/ArduinoCore-samd> |

The Arduino toolchain may install additional compiler, uploader, and platform
packages under their respective licenses. Review the dependency set produced by
the release build before distributing binaries.

## Trademarks

Arduino, FastLED, FlatLaf, jSerialComm, JSON.simple, Roll20, Dungeons & Dragons,
and other third-party names belong to their respective owners. Their mention
describes dependencies, compatibility, or research and does not imply
endorsement.
