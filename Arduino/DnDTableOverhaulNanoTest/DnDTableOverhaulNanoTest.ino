#include <FastLED.h>

#define NUM_LEDS 300
#define DATA_PIN 5
#define BRIGHTNESS  100
#define LED_TYPE   WS2812B
#define COLOR_ORDER   GRB
#define AUTO_SELECT_BACKGROUND_COLOR 0

#define COOL_LIKE_INCANDESCENT 1
#define MAX_PLAYERS 8
#define SKETCH_VERSION "NanoCombatTest 2026-08-02.3"

CRGBArray<NUM_LEDS> leds;
CRGB gBackgroundColor = CRGB::Black;
CRGBPalette16 gCurrentPalette;

bool monochrome = false;
bool upsideDown = false;

uint8_t breath = 0;
boolean breatheIn = true;

char effect = 'w';

byte brightness = 0;
byte fadeAmount = 5;

char prevEffect = 'X';
boolean combatMode = false;
boolean wasInCombatMode = false;

byte numPlayers = 4;
int separatorIndices[16] = {0, 60, 62, 122, 173, 235, 237, 299, 0, 0, 0, 0, 0, 0, 0, 0};
unsigned long lastCombatFrameMs = 0;
char ambientEffectBeforeCombat = 'w';
boolean serialFlag;
boolean flashbangOff = true;
boolean needsUpdate = false;

void setup(){
  FastLED.delay( 2000 );
//  FastLED.setMaxPowerInVoltsAndMilliamps( VOLTS, MAX_MA);
  FastLED.addLeds<LED_TYPE,DATA_PIN,COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip).setTemperature(OvercastSky);
  FastLED.setMaxRefreshRate(90);
  FastLED.setBrightness(  BRIGHTNESS );
  Serial.begin(9600);
  Serial.println(SKETCH_VERSION);
  resetCombatState();
  showBootMarker();
  FastLED.delay(10);
}

void loop(){
  if(Serial.available()) {
    serialFlag = true;
    getDataString();
//    FastLED.delay(10);
  } else {
    serialFlag = false;
    if (!combatMode) {
      if (wasInCombatMode) {
      }
      wasInCombatMode = false;
      if(effect == 'w') water();
      else {
        doEffect();
      }
    } else {
      wasInCombatMode = true;
      renderCombatMode();
    }
  }
//  FastLED.delay(10);
}

void doEffect() {
  switch (effect) {
      case '?':
        testing();
        break;
      case '#':
        break;
      case '$':
        // clear the LEDs
        leds = 0;
        FastLED.show();
        FastLED.show();
        effect = '#'; // hold until given a new effect
        break;
      case 'd':
        day();
        break;
      case 'F':
        fire();
        break;
      case 'n':
        night();
        break;
      case 'w':
        water();
        break;
      case 'f':
        flashbang();
        break;
      case 'c':
        candleLight();
        break;
      case 'u':
        purple();
        break;
      case 'h':
        cherry();
        break;
      case 't':
        forest();
        break;
      case 'U':
        thunder(8);
        break;
      case 'm':
        morn();
        break;
      case 'S':
        summer();
        break;
      case 's':
        snow();
        break;
      case 'A':
        fall();
        break;
      case 'e':
        eve();
        break;
      case 'b':
        cyber();
        break;
      case 'r':
        rain();
        break;
      case 'V':
        divine();
        break;
      case 'W':
        winter();
        break;
      case 'T':
        typhoon();
        break;
      case 'R':
        ruby();
        break;
      case 'X':
        Off();
      default:
        break;
    }
}

void getDataString(){
  Serial.setTimeout(50);

  while (Serial.available() && Serial.peek() != '#') {
    Serial.read();
  }

  if (!Serial.available()) {
    return;
  }

  Serial.read();
  String payload = Serial.readStringUntil('#');
  parseDataString("#" + payload + "#");
}

void parseDataString(String toBeParsed){
    int startIndex = toBeParsed.indexOf('#');
    int endIndex = toBeParsed.lastIndexOf('#');

    if (startIndex < 0 || endIndex <= startIndex) {
      return;
    }

    String data = toBeParsed.substring(startIndex + 1, endIndex);

    if (parseCompactCommand(data)) {
      return;
    }

    if (data.charAt(0) == 'S') {
      parseLegacyPayload(data);
      return;
    }

    if (data.charAt(0) == 'N') {
      char currentEffect = data.charAt(1);
      setCombatMode(false);
      effect = currentEffect;
    } else if (data.charAt(0) == 'C') {
      setCombatMode(true);
    } else {
      return;
    }

}
