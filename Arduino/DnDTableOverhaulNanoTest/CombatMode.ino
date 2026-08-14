byte clampByteValue(int value, byte minimumValue, byte maximumValue) {
  if (value < minimumValue) {
    return minimumValue;
  }
  if (value > maximumValue) {
    return maximumValue;
  }
  return value;
}

String fieldForKey(const String& data, char key) {
  int startIndex = data.indexOf(key);
  if (startIndex < 0) {
    return "";
  }

  int valueStart = startIndex + 1;
  if (valueStart < data.length() && data.charAt(valueStart) == ':') {
    valueStart++;
  }

  int valueEnd = data.indexOf('*', valueStart);
  if (valueEnd < 0) {
    valueEnd = data.length();
  }

  return data.substring(valueStart, valueEnd);
}

CRGB healthColorFor(byte hp) {
  if (hp > 60) {
    return CRGB::Green;
  }
  if (hp > 30) {
    return CRGB::Yellow;
  }
  if (hp > 0) {
    return CRGB::Red;
  }
  return CRGB(18, 0, 0);
}

class HealthBar {
  public:
    void configure(int startLed, int endLed) {
      if (startLed <= endLed) {
        start = constrain(startLed, 0, NUM_LEDS - 1);
        end = constrain(endLed, 0, NUM_LEDS - 1);
      } else {
        start = constrain(endLed, 0, NUM_LEDS - 1);
        end = constrain(startLed, 0, NUM_LEDS - 1);
      }
    }

    void reset(byte hp = 100) {
      current = hp;
      maximum = 100;
      clearDeathSaves();
      setTargetPercent(hp);
      displayedPercent = targetPercent;
      displayedOverhealPercent = targetOverhealPercent;
    }

    void setTargetHealth(uint16_t currentHp, uint16_t maxHp) {
      current = currentHp;
      maximum = max(maxHp, (uint16_t)1);
      if (current > 0) {
        clearDeathSaves();
      }

      uint32_t percent = ((uint32_t)current * 100) / maximum;
      setTargetPercent(percent);
    }

    void setTargetPercent(uint16_t percent) {
      targetPercent = clampByteValue(percent, 0, 100);
      targetOverhealPercent = percent > 100 ? clampByteValue(percent - 100, 0, 100) : 0;
    }

    void setDeathSaves(byte successes, byte failures) {
      deathSaveSuccesses = clampByteValue(successes, 0, 3);
      deathSaveFailures = clampByteValue(failures, 0, 3);
      if (hasDeathSaves()) {
        current = 0;
        targetPercent = 0;
        targetOverhealPercent = 0;
        displayedPercent = 0;
        displayedOverhealPercent = 0;
      }
    }

    void clearDeathSaves() {
      deathSaveSuccesses = 0;
      deathSaveFailures = 0;
    }

    bool hasDeathSaves() const {
      return deathSaveSuccesses > 0 || deathSaveFailures > 0;
    }

    bool isDownWithSaves() const {
      return current == 0;
    }

    bool isStable() const {
      return isDownWithSaves() && deathSaveSuccesses >= 3;
    }

    bool isDead() const {
      return isDownWithSaves() && deathSaveFailures >= 3;
    }

    byte deathState() const {
      if (!isDownWithSaves() || !hasDeathSaves()) {
        return 0;
      }
      if (isStable()) {
        return 2;
      }
      if (isDead()) {
        return 3;
      }
      return 1;
    }

    bool stepTowardTarget() {
      if (isDownWithSaves()) {
        return false;
      }

      bool changed = false;

      if (displayedPercent < targetPercent) {
        displayedPercent++;
        changed = true;
      } else if (displayedPercent > targetPercent) {
        displayedPercent--;
        changed = true;
      }

      if (displayedOverhealPercent < targetOverhealPercent) {
        displayedOverhealPercent++;
        changed = true;
      } else if (displayedOverhealPercent > targetOverhealPercent) {
        displayedOverhealPercent--;
        changed = true;
      }

      return changed;
    }

    void draw(CRGBArray<NUM_LEDS>& output) const {
      if (isStable()) {
        drawStableBlink(output);
        return;
      }
      if (isDead()) {
        clearRange(output);
        return;
      }
      if (isDownWithSaves()) {
        drawDeathSaves(output, 100, false);
        return;
      }

      int length = barLength();
      int litPixels = map(displayedPercent, 0, 100, 0, length);
      int overhealPixels = map(displayedOverhealPercent, 0, 100, 0, length);
      CRGB barColor = healthColorFor(displayedPercent);

      for (int offset = 0; offset < length; offset++) {
        int ledIndex = ledForOffset(offset);
        output[ledIndex] = offset < litPixels ? barColor : CRGB(4, 0, 0);
        if (offset < overhealPixels) {
          output[ledIndex] = CRGB(0, 160, 255);
        }
      }
    }

    void drawDeathSaves(CRGBArray<NUM_LEDS>& output, byte revealPercent, bool forceAllSections) const {
      int length = barLength();
      int visiblePixels = map(revealPercent, 0, 100, 0, length);
      int slotSeparatorPixels = 5;
      int slotPixels = max(1, (length - slotSeparatorPixels) / 6);

      for (int offset = 0; offset < length; offset++) {
        int ledIndex = ledForOffset(offset);
        if (offset >= visiblePixels) {
          output[ledIndex] = CRGB::Black;
          continue;
        }

        int slotUnit = slotPixels + 1;
        byte section = min((int)(offset / slotUnit), 5);
        bool separator = (offset % slotUnit) == slotPixels && section < 5;
        bool filled = forceAllSections;
        if (!filled && section < 3) {
          filled = section < deathSaveSuccesses;
        }
        if (!filled && section >= 3) {
          filled = (section - 3) < deathSaveFailures;
        }

        if (separator) {
          output[ledIndex] = CRGB(36, 36, 36);
        } else if (!filled) {
          output[ledIndex] = CRGB(3, 0, 0);
        } else if (section < 3) {
          output[ledIndex] = CRGB::Green;
        } else {
          output[ledIndex] = CRGB(220, 0, 0);
        }
      }
    }

    void drawStableBlink(CRGBArray<NUM_LEDS>& output) const {
      clearRange(output);
      if ((millis() / 350) % 2 == 0) {
        output[farLed()] = CRGB(120, 255, 160);
      }
    }

    void clearRange(CRGBArray<NUM_LEDS>& output) const {
      for (int offset = 0; offset < barLength(); offset++) {
        output[ledForOffset(offset)] = CRGB::Black;
      }
    }

    int barLength() const {
      return end - start + 1;
    }

    int ledForOffset(int offset) const {
      return upsideDown ? end - offset : start + offset;
    }

    int farLed() const {
      return upsideDown ? start : end;
    }

    int start = 0;
    int end = 0;
    uint16_t current = 100;
    uint16_t maximum = 100;
    byte targetPercent = 100;
    byte displayedPercent = 100;
    byte targetOverhealPercent = 0;
    byte displayedOverhealPercent = 0;
    byte deathSaveSuccesses = 0;
    byte deathSaveFailures = 0;
};

class CombatDisplay {
  public:
    void reset(byte players) {
      playerCount = clampByteValue(players, 1, MAX_PLAYERS);
      useDefaultTableSegments();
      for (byte player = 0; player < MAX_PLAYERS; player++) {
        bars[player].reset(100);
      }
      initialized = true;
      animating = false;
      dirty = true;
    }

    void setPlayerCount(byte players) {
      playerCount = clampByteValue(players, 1, MAX_PLAYERS);
      if (playerCount == 4) {
        useDefaultTableSegments();
      } else {
        useEvenSegments();
      }
      initialized = true;
      dirty = true;
    }

    void setRange(byte player, int startLed, int endLed) {
      if (player >= MAX_PLAYERS) {
        return;
      }
      bars[player].configure(startLed, endLed);
      separatorIndices[player * 2] = bars[player].start;
      separatorIndices[player * 2 + 1] = bars[player].end;
      dirty = true;
    }

    void applyHpList(String values) {
      for (byte player = 0; player < MAX_PLAYERS; player++) {
        int separatorIndex = values.indexOf(',');
        String token = separatorIndex >= 0 ? values.substring(0, separatorIndex) : values;
        token.trim();

        if (token.length() > 0) {
          int slashIndex = token.indexOf('/');
          if (slashIndex >= 0) {
            uint16_t currentHp = token.substring(0, slashIndex).toInt();
            uint16_t maxHp = token.substring(slashIndex + 1).toInt();
            bars[player].setTargetHealth(currentHp, maxHp);
          } else {
            bars[player].setTargetPercent(token.toInt());
            if (token.toInt() > 0) {
              bars[player].clearDeathSaves();
            }
          }
        }

        if (separatorIndex < 0) {
          break;
        }
        values = values.substring(separatorIndex + 1);
      }
      dirty = true;
      animating = true;
    }

    void applyDeathSaveList(String values) {
      for (byte player = 0; player < MAX_PLAYERS; player++) {
        int separatorIndex = values.indexOf(',');
        String token = separatorIndex >= 0 ? values.substring(0, separatorIndex) : values;
        token.trim();

        if (token.length() > 0) {
          byte oldState = bars[player].deathState();
          byte successes = 0;
          byte failures = 0;
          int slashIndex = token.indexOf('/');

          if (slashIndex >= 0) {
            successes = clampByteValue(token.substring(0, slashIndex).toInt(), 0, 3);
            failures = clampByteValue(token.substring(slashIndex + 1).toInt(), 0, 3);
          } else if (token.length() >= 2) {
            successes = clampByteValue(token.substring(0, 1).toInt(), 0, 3);
            failures = clampByteValue(token.substring(1, 2).toInt(), 0, 3);
          }

          bars[player].setDeathSaves(successes, failures);
          animateDeathSaveTransition(player, oldState, bars[player].deathState());
        }

        if (separatorIndex < 0) {
          break;
        }
        values = values.substring(separatorIndex + 1);
      }
      dirty = true;
    }

    void clearDeathSaves() {
      for (byte player = 0; player < MAX_PLAYERS; player++) {
        bars[player].clearDeathSaves();
      }
      dirty = true;
    }

    void useEvenSegments() {
      int separatorCount = playerCount - 1;
      int availablePixels = NUM_LEDS - separatorCount;
      int segmentLength = availablePixels / playerCount;
      int ledIndex = 0;

      for (byte player = 0; player < playerCount && player < MAX_PLAYERS; player++) {
        int endLed = player == playerCount - 1 ? NUM_LEDS - 1 : ledIndex + segmentLength - 1;
        setRange(player, ledIndex, endLed);
        ledIndex = endLed + 2;
      }
    }

    void useDefaultTableSegments() {
      playerCount = 4;
      setRange(0, 0, 60);
      setRange(1, 62, 122);
      setRange(2, 173, 235);
      setRange(3, 237, 299);
    }

    void draw(byte revealPercent = 100) {
      ensureInitialized();
      FastLED.clear(false);

      for (byte player = 0; player < playerCount && player < MAX_PLAYERS; player++) {
        bars[player].draw(leds);
        drawSeparator(player);
      }

      if (revealPercent < 100) {
        int visiblePixels = map(revealPercent, 0, 100, 0, NUM_LEDS);
        for (int ledIndex = visiblePixels; ledIndex < NUM_LEDS; ledIndex++) {
          leds[ledIndex] = CRGB::Black;
        }
      }

      FastLED.show();
      dirty = false;
    }

    bool update() {
      ensureInitialized();
      bool anyChanged = false;
      bool hasStableBlink = false;
      for (byte player = 0; player < playerCount && player < MAX_PLAYERS; player++) {
        anyChanged = bars[player].stepTowardTarget() || anyChanged;
        hasStableBlink = bars[player].isStable() || hasStableBlink;
      }

      if (anyChanged || dirty || hasStableBlink) {
        draw();
      }

      animating = anyChanged;
      return anyChanged || hasStableBlink;
    }

    byte playerCount = 7;
    HealthBar bars[MAX_PLAYERS];
    bool dirty = true;
    bool animating = false;
    bool initialized = false;

  private:
    void ensureInitialized() {
      if (!initialized) {
        reset(numPlayers);
      }
    }

    void drawSeparator(byte player) {
      if (player == 0) {
        return;
      }

      int separatorLed = bars[player].start - 1;
      if (separatorLed >= 0 && separatorLed < NUM_LEDS) {
        leds[separatorLed] = CRGB::White;
      }
    }

    void drawPlayerDeathSaves(byte player, byte revealPercent, bool forceAllSections) {
      draw();
      bars[player].drawDeathSaves(leds, revealPercent, forceAllSections);
      drawSeparator(player);
      FastLED.show();
    }

    void flashPlayerRed(byte player) {
      for (byte flash = 0; flash < 3; flash++) {
        draw();
        for (int offset = 0; offset < bars[player].barLength(); offset++) {
          leds[bars[player].ledForOffset(offset)] = CRGB::Red;
        }
        FastLED.show();
        FastLED.delay(110);
        draw();
        FastLED.delay(90);
      }
    }

    void revealPlayerDeathSaves(byte player) {
      for (byte reveal = 0; reveal <= 100; reveal += 5) {
        drawPlayerDeathSaves(player, reveal, false);
        FastLED.delay(18);
      }
    }

    void scrollStableOff(byte player) {
      for (int reveal = 100; reveal >= 0; reveal -= 5) {
        drawPlayerDeathSaves(player, reveal, false);
        FastLED.delay(18);
      }
    }

    void scrollDeadOff(byte player) {
      byte delayMs = 12;
      for (int reveal = 100; reveal >= 0; reveal -= 4) {
        drawPlayerDeathSaves(player, reveal, true);
        FastLED.delay(delayMs);
        delayMs = min((int)delayMs + 4, 95);
      }
    }

    void animateDeathSaveTransition(byte player, byte oldState, byte newState) {
      if (player >= playerCount || newState == 0 || oldState == newState) {
        return;
      }

      if (oldState == 0) {
        flashPlayerRed(player);
        revealPlayerDeathSaves(player);
      }

      if (newState == 2) {
        scrollStableOff(player);
      } else if (newState == 3) {
        scrollDeadOff(player);
      }
    }
};

CombatDisplay combatDisplay;

void showBootMarker() {
  const CRGB arcGold = CRGB(255, 180, 32);
  const CRGB hotWhite = CRGB(255, 245, 180);
  const CRGB armorRed = CRGB(180, 8, 0);
  const byte cometSize = 8;

  FastLED.clear(true);

  for (byte bounce = 0; bounce < 2; bounce++) {
    int startPosition = bounce % 2 == 0 ? 0 : NUM_LEDS - 1;
    int endPosition = bounce % 2 == 0 ? NUM_LEDS - 1 : 0;
    int direction = startPosition < endPosition ? 1 : -1;

    for (int head = startPosition;
         direction > 0 ? head <= endPosition : head >= endPosition;
         head += direction * 9) {
      fadeToBlackBy(leds, NUM_LEDS, 72);

      for (byte tail = 0; tail < cometSize; tail++) {
        int ledIndex = head - (direction * tail);
        if (ledIndex >= 0 && ledIndex < NUM_LEDS) {
          byte brightness = 255 - (tail * 24);
          CRGB tailColor = tail < 2 ? hotWhite : arcGold;
          tailColor.nscale8_video(brightness);
          leds[ledIndex] += tailColor;
        }
      }

      int accentBehind = head - (direction * 11);
      int accentAhead = head + (direction * 5);
      if (accentBehind >= 0 && accentBehind < NUM_LEDS) {
        leds[accentBehind] += armorRed;
      }
      if (accentAhead >= 0 && accentAhead < NUM_LEDS) {
        leds[accentAhead] += armorRed;
      }

      FastLED.show();
      FastLED.delay(5);
    }
  }

  FastLED.clear(true);
}

void showPingMarker() {
  fill_solid(leds, NUM_LEDS, CRGB(0, 24, 0));
  FastLED.show();
  FastLED.delay(70);
  FastLED.clear(true);

  if (combatMode) {
    combatDisplay.dirty = true;
    needsUpdate = true;
  }
}

void combatIntro() {
  for (byte flash = 0; flash < 3; flash++) {
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    FastLED.delay(120);
    FastLED.clear(true);
    FastLED.delay(120);
  }
}

void revealCombatBars() {
  for (byte reveal = 0; reveal <= 100; reveal += 4) {
    combatDisplay.draw(reveal);
    FastLED.delay(12);
  }
}

void hideCombatBars() {
  for (int reveal = 100; reveal >= 0; reveal -= 4) {
    combatDisplay.draw(reveal);
    FastLED.delay(12);
  }
  FastLED.clear(true);
}

void setCombatMode(bool enabled) {
  if (enabled == combatMode) {
    needsUpdate = true;
    combatDisplay.dirty = true;
    return;
  }

  if (enabled) {
    ambientEffectBeforeCombat = effect;
    combatIntro();
    combatDisplay.draw();
    revealCombatBars();
  } else {
    hideCombatBars();
    effect = ambientEffectBeforeCombat;
    prevEffect = effect;
  }

  combatMode = enabled;
  wasInCombatMode = enabled;
  needsUpdate = enabled;
}

void setAmbientEffect(char nextEffect) {
  prevEffect = effect;
  effect = nextEffect;
  setCombatMode(false);
  if (effect == 'f') {
    flashbangOff = !flashbangOff;
  } else {
    flashbangOff = true;
  }
}

void parseHpList(String values) {
  combatDisplay.applyHpList(values);
  needsUpdate = true;
}

void parseDeathSaveList(String values) {
  combatDisplay.applyDeathSaveList(values);
  needsUpdate = true;
}

void parseIndexList(String values) {
  byte player = 0;
  while (player < MAX_PLAYERS && values.length() > 0) {
    int commaIndex = values.indexOf(',');
    int dashIndex = values.indexOf('-');

    if (dashIndex >= 0 && (commaIndex < 0 || dashIndex < commaIndex)) {
      String startToken = values.substring(0, dashIndex);
      String rest = values.substring(dashIndex + 1);
      commaIndex = rest.indexOf(',');
      String endToken = commaIndex >= 0 ? rest.substring(0, commaIndex) : rest;
      combatDisplay.setRange(player, startToken.toInt(), endToken.toInt());
      values = commaIndex >= 0 ? rest.substring(commaIndex + 1) : "";
    } else {
      int nextCommaIndex = commaIndex >= 0 ? values.indexOf(',', commaIndex + 1) : -1;
      String startToken = commaIndex >= 0 ? values.substring(0, commaIndex) : values;
      String endToken = nextCommaIndex >= 0 ? values.substring(commaIndex + 1, nextCommaIndex) : "";
      if (startToken.length() > 0 && endToken.length() > 0) {
        combatDisplay.setRange(player, startToken.toInt(), endToken.toInt());
      }
      values = nextCommaIndex >= 0 ? values.substring(nextCommaIndex + 1) : "";
    }

    player++;
  }
  needsUpdate = true;
}

bool parseCompactCommand(const String& data) {
  if (data == "PING") {
    Serial.println(SKETCH_VERSION);
    showPingMarker();
    return true;
  }

  if (data == "TEST") {
    runCombatTestSequence();
    return true;
  }

  if (data == "DEMO") {
    runPresentationDemoSequence();
    return true;
  }

  if (data == "DSTEST") {
    runDeathSaveTestSequence();
    return true;
  }

  if (data == "DSCLEAR") {
    combatDisplay.clearDeathSaves();
    needsUpdate = true;
    return true;
  }

  if (data == "OH" || data == "OVERHEAL") {
    parseHpList("60/40,60/40,60/40,60/40");
    setCombatMode(true);
    return true;
  }

  if (data.startsWith("A:") || data.startsWith("E:")) {
    if (data.length() >= 3) {
      setAmbientEffect(data.charAt(2));
    }
    return true;
  }

  if (data.startsWith("C:")) {
    setCombatMode(data.charAt(2) == '1' || data.charAt(2) == 't' || data.charAt(2) == 'T');
    return true;
  }

  if (data.startsWith("N:")) {
    numPlayers = clampByteValue(data.substring(2).toInt(), 1, MAX_PLAYERS);
    combatDisplay.setPlayerCount(numPlayers);
    needsUpdate = true;
    return true;
  }

  if (data.startsWith("HP:")) {
    parseHpList(data.substring(3));
    setCombatMode(true);
    return true;
  }

  if (data.startsWith("DS:")) {
    setCombatMode(true);
    parseDeathSaveList(data.substring(3));
    return true;
  }

  if (data.startsWith("IDX:")) {
    parseIndexList(data.substring(4));
    needsUpdate = true;
    return true;
  }

  return false;
}

void parseLegacyPayload(const String& data) {
  String playerField = fieldForKey(data, 'N');
  if (playerField.length() > 0) {
    numPlayers = clampByteValue(playerField.toInt(), 1, MAX_PLAYERS);
    combatDisplay.setPlayerCount(numPlayers);
  }

  String indexField = fieldForKey(data, 'I');
  if (indexField.length() > 0) {
    parseIndexList(indexField);
  }

  String hpField = fieldForKey(data, 'P');
  if (hpField.length() > 0) {
    parseHpList(hpField);
  }

  String deathSaveField = fieldForKey(data, 'D');
  if (deathSaveField.length() > 0) {
    parseDeathSaveList(deathSaveField);
  }

  String effectField = fieldForKey(data, 'E');
  if (effectField.length() > 0) {
    prevEffect = effect;
    effect = effectField.charAt(0);
  }

  String combatField = fieldForKey(data, 'C');
  if (combatField.length() > 0) {
    setCombatMode(combatField.charAt(0) == 't');
  }

  needsUpdate = true;
}

void resetCombatState() {
  numPlayers = 4;
  combatDisplay.reset(numPlayers);
  needsUpdate = true;
}

void runCombatFrames(unsigned long durationMs) {
  unsigned long startTime = millis();
  while (millis() - startTime < durationMs) {
    renderCombatMode();
    FastLED.delay(20);
  }
}

void clearDemoFrame() {
  serialFlag = false;
  FastLED.clear(true);
  FastLED.delay(80);
}

void printDemoCheckpoint(const char* label) {
  Serial.print("DEMO: ");
  Serial.println(label);
}

void runAmbientFrames(char demoEffect, unsigned long durationMs) {
  unsigned long startTime = millis();
  while (millis() - startTime < durationMs) {
    serialFlag = false;
    switch (demoEffect) {
      case 'w':
        pacifica_loop();
        FastLED.show();
        break;
      case 'F':
        fire();
        break;
      case 't':
        forest();
        break;
      case 'r':
        rain();
        break;
      case 'h':
        cherry();
        break;
      case 'c':
        candleLight();
        break;
      case 'd':
        day();
        break;
      case 'n':
        night();
        break;
      default:
        doEffect();
        break;
    }
    FastLED.delay(20);
  }
}

void runDemoAmbientEffect(char demoEffect, unsigned long durationMs) {
  combatMode = false;
  wasInCombatMode = false;
  needsUpdate = false;
  combatDisplay.dirty = false;
  serialFlag = false;
  setAmbientEffect(demoEffect);
  clearDemoFrame();
  runAmbientFrames(demoEffect, durationMs);
}

void runDemoThunderstorm(unsigned long durationMs) {
  combatMode = false;
  wasInCombatMode = false;
  needsUpdate = false;
  combatDisplay.dirty = false;
  serialFlag = false;
  setAmbientEffect('r');
  clearDemoFrame();
  unsigned long startTime = millis();
  unsigned long nextStrikeMs = startTime + 900;

  while (millis() - startTime < durationMs) {
    serialFlag = false;
    rain();
    if (millis() >= nextStrikeMs) {
      for (byte flash = 0; flash < 3; flash++) {
        for (int ledIndex = 0; ledIndex < NUM_LEDS; ledIndex += 5) {
          leds[ledIndex] = CRGB::White;
        }
        FastLED.show();
        FastLED.delay(35);
        rain();
        FastLED.delay(75);
      }
      nextStrikeMs = millis() + 1600;
    }
    FastLED.delay(20);
  }
}

void runCombatTestSequence() {
  char returnEffect = effect;

  resetCombatState();
  ambientEffectBeforeCombat = returnEffect;
  setCombatMode(true);
  runCombatFrames(900);

  parseHpList("60/40,60/40,60/40,60/40");
  runCombatFrames(2400);

  parseHpList("40/40,48/40,22/40,10/40");
  runCombatFrames(1800);

  parseHpList("50/40,26/40,8/40,44/40");
  runCombatFrames(2600);

  parseHpList("40/40,32/40,18/40,8/40");
  runCombatFrames(2200);

  parseHpList("44/40,36/40,24/40,12/40");
  runCombatFrames(1600);

  setCombatMode(false);
}

void runDeathSaveTestSequence() {
  char returnEffect = effect;

  resetCombatState();
  ambientEffectBeforeCombat = returnEffect;
  setCombatMode(true);
  parseHpList("0/40,0/40,0/40,0/40");
  runCombatFrames(700);

  parseDeathSaveList("1/0,0/1,2/0,0/2");
  runCombatFrames(1800);

  parseDeathSaveList("2/1,1/2,2/1,1/2");
  runCombatFrames(1800);

  parseDeathSaveList("3/0,0/3,2/2,1/1");
  runCombatFrames(2600);

  parseHpList("12/40,0/40,18/40,40/40");
  runCombatFrames(1800);

  setCombatMode(false);
}

void runPresentationDemoSequence() {
  Serial.println("DEMO: start");
  combatMode = false;
  wasInCombatMode = false;
  effect = 'w';
  serialFlag = false;
  resetCombatState();
  printDemoCheckpoint("startup marker");
  showBootMarker();

  printDemoCheckpoint("water");
  runDemoAmbientEffect('w', 10000);
  printDemoCheckpoint("fire");
  runDemoAmbientEffect('F', 6500);
  printDemoCheckpoint("forest");
  runDemoAmbientEffect('t', 6500);
  printDemoCheckpoint("rain");
  runDemoAmbientEffect('r', 6500);
  printDemoCheckpoint("thunderstorm");
  runDemoThunderstorm(6500);
  printDemoCheckpoint("cherry blossom");
  runDemoAmbientEffect('h', 6500);
  printDemoCheckpoint("candle");
  runDemoAmbientEffect('c', 6500);
  printDemoCheckpoint("day");
  runDemoAmbientEffect('d', 6500);
  printDemoCheckpoint("night");
  runDemoAmbientEffect('n', 6500);

  printDemoCheckpoint("combat intro");
  resetCombatState();
  ambientEffectBeforeCombat = 'w';
  effect = 'w';
  setCombatMode(true);
  runCombatFrames(1500);

  printDemoCheckpoint("combat full hp");
  parseHpList("40/40,40/40,40/40,40/40");
  runCombatFrames(1800);

  printDemoCheckpoint("combat damage");
  parseHpList("32/40,26/40,40/40,18/40");
  runCombatFrames(2600);

  printDemoCheckpoint("combat heal and overheal");
  parseHpList("40/40,18/40,48/40,8/40");
  runCombatFrames(3200);

  printDemoCheckpoint("combat extra hp");
  parseHpList("52/40,30/40,44/40,16/40");
  runCombatFrames(3200);

  printDemoCheckpoint("combat downed players");
  parseHpList("52/40,0/40,44/40,0/40");
  runCombatFrames(1600);

  printDemoCheckpoint("death saves first rolls");
  parseDeathSaveList("0/0,1/0,0/0,0/1");
  runCombatFrames(2200);

  printDemoCheckpoint("death saves second rolls");
  parseDeathSaveList("0/0,2/0,0/0,0/2");
  runCombatFrames(2200);

  printDemoCheckpoint("death saves stable and failure");
  parseDeathSaveList("0/0,3/0,0/0,0/3");
  runCombatFrames(3600);

  printDemoCheckpoint("healing clears death saves");
  parseHpList("40/40,12/40,40/40,18/40");
  runCombatFrames(2600);

  printDemoCheckpoint("return to water");
  setCombatMode(false);
  runDemoAmbientEffect('w', 8000);
  Serial.println("DEMO: end");
}

void renderCombatMode() {
  unsigned long now = millis();
  if (now - lastCombatFrameMs < 25) {
    return;
  }
  lastCombatFrameMs = now;

  bool stillAnimating = combatDisplay.update();
  needsUpdate = stillAnimating;
}
