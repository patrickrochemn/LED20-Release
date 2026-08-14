# Electrical and Soldering Safety

LED20 is a prototype, not a certified consumer product. This guide identifies
minimum precautions; it is not a substitute for an electrical design review,
local electrical code, component datasheets, or qualified professional advice.

## Reference platform

The supported development target is the **Arduino Nano 33 IoT** using 3.3 V
logic. Use Arduino's official [Nano 33 IoT product documentation][nano-docs],
[datasheet][nano-datasheet], and [pinout][nano-pinout] as the authority for
board limits and connections.

Important design rules:

- Treat every Nano 33 IoT I/O pin as 3.3 V logic. Do not apply 5 V to an I/O
  pin.
- Use a suitable 3.3 V-to-5 V logic-level shifter when the selected LED strip
  requires a 5 V data-high level.
- Never power a table-length LED strip through the Nano, its USB connector, or
  an I/O pin.
- Power the Nano and LEDs according to their respective datasheets, and join
  logic ground and LED-supply ground at a deliberate common reference.
- Do not connect two power sources to the same rail unless the design explicitly
  supports and isolates that arrangement.

## Power budget

Calculate the installation before selecting a supply or wire:

```text
estimated current = LED count × worst-case current per LED
design current = estimated current × engineering margin
```

Use the LED manufacturer's specified worst-case current rather than a generic
internet estimate. Full-brightness white is commonly the highest-load operating
case. Firmware brightness limits are useful during normal operation but are not
a substitute for correctly sized wiring, supplies, connectors, and protection.

- Use a listed, enclosed power supply with the correct output voltage.
- Do not use exposed mains terminals in a player-accessible or open table area.
- Size wire and connectors for the expected continuous current, installation
  temperature, bundle size, and run length.
- Provide branch fusing close to the source. Each fuse must protect the wire
  downstream of it, not merely the power supply.
- Add power injection based on measured voltage drop and the strip
  manufacturer's guidance. Do not assume one feed point is adequate.
- Provide strain relief so movement cannot load solder joints or board headers.
- Keep ventilation paths open and separate low-voltage electronics from drink
  locations.

## First-power procedure

1. Disconnect the LED supply and USB.
2. Inspect polarity, exposed conductors, connector orientation, insulation,
   strain relief, and fuse values.
3. Use a multimeter to check for a short between supply positive and ground.
4. Power the controller without the LED load and verify its voltage.
5. Power a short, fused LED test segment at a conservative current limit.
6. Verify data level, common ground, color order, and brightness limiting.
7. Increase the connected load in stages while measuring voltage drop,
   connector temperature, wire temperature, and supply loading.
8. Stop immediately if a connector, wire, fuse holder, board, or supply becomes
   unexpectedly hot, discolors, smells, or behaves intermittently.

Never probe or rewire the installation while it is energized unless the
measurement specifically requires live testing and the operator knows how to do
so safely.

## Soldering

Read Arduino's official [Guide to Soldering][arduino-soldering] before assembling
the controller or attaching headers.

- Work on a stable, uncluttered, nonflammable surface with good lighting.
- Vent solder fumes away from the face; use local fume extraction.
- Wear eye protection, especially when trimming leads or handling molten solder.
- Treat the iron, stand, freshly soldered joints, and clipped leads as hot.
- Return the iron to its stand whenever it is not in your hand.
- Keep the power cable out of the working path and flammable materials away.
- Wash hands after handling solder and flux, particularly when using leaded
  solder. Do not eat or drink at the soldering station.
- Disconnect all table power and USB before soldering.
- Inspect for bridges, cold joints, loose strands, damaged insulation, and
  reversed polarity before applying power.

For a removable controller, consider Arduino's [Nano Screw Terminal
Adapter][terminal-adapter] or an equivalent appropriately rated connector system
instead of soldering field wiring directly to the Nano.

## Installation and operating checklist

- [ ] Supply voltage matches the LED strip and downstream devices
- [ ] Nano 33 IoT I/O is protected from 5 V
- [ ] Logic-level shifting is installed if required
- [ ] LED power bypasses the Nano and USB connector
- [ ] Grounds share a deliberate reference
- [ ] Conductors and connectors are rated for calculated current
- [ ] Every branch is fused to protect its downstream wire
- [ ] Power injection and voltage drop have been tested under worst-case load
- [ ] Mains wiring is enclosed and inaccessible
- [ ] Connections have insulation and strain relief
- [ ] Electronics are protected from spills and have ventilation
- [ ] A reachable master disconnect is identified
- [ ] The system has passed staged first-power testing

## References

- [Arduino Nano 33 IoT documentation][nano-docs]
- [Arduino Nano 33 IoT datasheet][nano-datasheet]
- [Arduino Nano 33 IoT pinout][nano-pinout]
- [Arduino Guide to Soldering][arduino-soldering]
- [Arduino guide to 3.3 V and 5 V supplies][logic-levels]
- [Arduino powering alternatives][powering]
- [Arduino power-consumption guide][power-consumption]
- [Arduino Nano Screw Terminal Adapter][terminal-adapter]

[nano-docs]: https://docs.arduino.cc/hardware/nano-33-iot
[nano-datasheet]: https://docs.arduino.cc/resources/datasheets/ABX00027-datasheet.pdf
[nano-pinout]: https://docs.arduino.cc/resources/pinouts/ABX00027-full-pinout.pdf
[arduino-soldering]: https://docs.arduino.cc/learn/electronics/soldering-basics/
[logic-levels]: https://docs.arduino.cc/learn/microcontrollers/5v-3v3/
[powering]: https://docs.arduino.cc/learn/electronics/power-pins/
[power-consumption]: https://docs.arduino.cc/learn/electronics/power-consumption/
[terminal-adapter]: https://docs.arduino.cc/hardware/nano-screw-terminal-adapter
