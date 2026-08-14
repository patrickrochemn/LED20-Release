# Contributing to LED20

LED20 is being prepared for a contributor-ready public release. Bug reports,
build notes, and design discussion are welcome. Contributions to the Java
software or Arduino firmware are submitted under Apache-2.0. Do not contribute
documentation, hardware designs, or media until their licensing terms are
explicitly established.

## Before opening a change

1. Describe the hardware target and LED layout involved.
2. Keep firmware, desktop-controller, documentation, and media changes separate
   when practical.
3. Do not include credentials, private character data, campaign notes, serial
   port names, or local IDE configuration.
4. Do not contribute images, fonts, music, video, or code unless you created it
   or can document a redistribution-compatible license.
5. Explain how the change was tested, including the board and LED count.

## Development expectations

- Java changes should build with Java 17 and Maven.
- Firmware changes should identify the tested board package and FastLED version.
- New serial-protocol behavior should be documented alongside the relevant
  sketch.
- Generated build output and local editor files should remain untracked.
- Safety-relevant hardware assumptions should be stated explicitly.

## Reporting security or privacy issues

Do not open a public issue containing an active credential, private character
sheet, campaign data, or other personal information. Until a private reporting
address is published, contact the repository owner through GitHub without
including the sensitive value itself.

## Contribution licensing

Java software and Arduino firmware contributions are licensed under
Apache-2.0, consistent with the repository's [`LICENSE`](LICENSE). Do not submit
documentation, hardware designs, or media unless their licensing terms are
explicitly established first.
