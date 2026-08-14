# Roll20 Integration Research

LED20 will consider Roll20 integration only if it can be implemented through a
documented and permitted interface. It will not advertise or ship an
undocumented scraping-based character integration.

## What Roll20 currently supports

Roll20 [Mod scripts][mod-intro] are JavaScript programs running in a server-side
sandbox associated with a game. Roll20 documents them as a Pro subscriber
feature; current Roll20 materials also describe Mod access for Pro and Elite
subscribers.

Mod scripts can react to game events and read character/attribute objects. That
makes them a plausible place to normalize hit points, temporary hit points,
death-save state, and conditions.

However, the [Roll20 sandbox model][sandbox] explicitly prevents outbound HTTP
requests and external script loading. A Mod script therefore cannot simply POST
state to the LED20 desktop controller. Premium access by itself does not provide
a supported external REST API for this repository.

## Research spike for Patrick and Logan

Before writing production code:

1. Create a dedicated Roll20 test game under the appropriate paid tier.
2. Confirm whether the campaign uses a legacy D&D sheet or the newer Beacon/D&D
   2024 sheet; their attribute access differs.
3. Write a minimal Mod script that reads only:
   - character identifier chosen by the GM
   - current and maximum HP
   - temporary HP
   - death saves
   - conditions needed by LED20
4. Confirm that every participating player has agreed to this use.
5. Identify a Roll20-supported transport from the sandbox to LED20. Do not use
   browser scraping, undocumented endpoints, session-cookie extraction, or a
   hidden browser extension as a workaround.
6. If no supported transport exists, keep manual controls as the public
   integration and document Roll20 synchronization as blocked.
7. Ask Roll20 support for written clarification before publishing any bridge
   whose compliance is uncertain.

## Proposed boundary if a supported transport becomes available

Keep Roll20-specific code separate from the core:

```text
Roll20 Mod script
  -> normalized, consented game-state message
  -> documented transport
  -> optional LED20 adapter
  -> existing serial protocol
  -> Nano 33 IoT
```

The GUI and firmware should continue working without a Roll20 subscription,
network connection, or campaign data. Tokens and configuration must remain local
and untracked.

## References

- [Roll20: Introduction to Mod Scripts (API)][mod-intro]
- [Roll20: API Objects][api-objects]
- [Roll20: API Sandbox Model][sandbox]
- [Roll20: D&D 2024/Beacon Mod migration guidance][beacon]

[mod-intro]: https://help.roll20.net/hc/en-us/articles/360037256714-Introduction-to-Mod-Scripts-API
[api-objects]: https://help.roll20.net/hc/en-us/articles/360037772793-API-Objects
[sandbox]: https://help.roll20.net/hc/en-us/articles/360037772853-API-Sandbox-Model
[beacon]: https://help.roll20.net/hc/en-us/articles/30377793782423-How-to-Update-Mod-Scripts-API-for-D-D-2024-Beacon
