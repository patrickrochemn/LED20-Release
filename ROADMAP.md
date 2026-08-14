# LED20 Roadmap

This roadmap describes release-readiness goals, not delivery promises.

## Public release foundation

- [x] Select Apache-2.0 for Java software and Arduino firmware
- [ ] Select licenses for hardware, documentation, and media
- [x] Add initial third-party dependency notices
- [x] Remove bundled GUI images with uncertain provenance
- [x] Remove bundled dependency JARs and rely on the Maven dependency graph
- [x] Remove machine-specific IDE configuration
- [ ] Add issue templates, a security contact, and a code of conduct

## Reproducible builds

- [ ] Pin and test supported Java, Maven, Arduino SAMD core, and FastLED versions
- [ ] Add automated Java build checks
- [ ] Add firmware compile checks for supported boards
- [ ] Publish checksums and build notes for tagged releases

## Hardware and firmware

- [ ] Document the electrical architecture, power budget, fusing, and injection
      points
- [ ] Publish a bill of materials with safe substitutions
- [x] Select the Arduino Nano 33 IoT as the reference target
- [ ] Define supported LED layouts for the Nano 33 IoT
- [ ] Version and document the serial protocol
- [ ] Add repeatable bench-test procedures

## Desktop controller

- [ ] Separate hardware configuration from application logic
- [ ] Improve serial connection and error handling
- [ ] Validate campaign-preset storage and migration
- [x] Remove the unsupported D&D Beyond integration
- [ ] Research a Roll20-supported integration with a Pro/Elite test campaign
- [ ] Package tested releases for supported operating systems

## Documentation and community

- [ ] Add architecture and wiring diagrams
- [ ] Add a first-build tutorial
- [ ] Publish a troubleshooting guide
- [ ] Label suitable first issues after the build is reproducible
- [ ] Link the website and community channels only after their content is current
