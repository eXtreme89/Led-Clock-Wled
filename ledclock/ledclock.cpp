#include "wled.h"
#include "layout.h"

#define LC_SENSOR_PIN 34
#define LC_BUZZER_PIN 12

class LedClockUsermod : public Usermod {
  private:
    bool enabled = true;
    bool hideZero = true;
    bool autoBrightness = false;   // av som standard tills flimret är utrett
    uint8_t minBrightness = 50;
    int separator = 2;             // 0 = på, 1 = av, 2 = blinkar

    float sensor = 4095;
    uint8_t scale = 255;
    int lastSecond = -1;
    unsigned long lastSample = 0;

  public:
    void setup() override {
      pinMode(LC_SENSOR_PIN, INPUT);
      pinMode(LC_BUZZER_PIN, OUTPUT);
      digitalWrite(LC_BUZZER_PIN, LOW);   // summern tyst
      sensor = analogRead(LC_SENSOR_PIN);
    }

    void loop() override {
      if (!enabled) return;
      bool redraw = false;
      if (millis() - lastSample >= 50) {
        lastSample = millis();
        sensor += (analogRead(LC_SENSOR_PIN) - sensor) * 0.02f;
        int target = 255;
        if (autoBrightness) target = minBrightness + (int)(sensor * (255 - minBrightness) / 4095.0f);
        target = constrain(target, 1, 255);
        // ändrar bara klockans egen dämpning, inte WLED:s status
        if (abs(target - (int)scale) > 3) { scale = target; redraw = true; }
      }
      int s = second(localTime);
      if (s != lastSecond) { lastSecond = s; redraw = true; }
      if (redraw) strip.trigger();
    }

    void handleOverlayDraw() override {
      if (!enabled) return;

      uint8_t sym[4] = {LC_DASH, LC_DASH, LC_DASH, LC_DASH};  // streck tills tiden synkats
      if (year(localTime) >= 2024) {
        int h = hour(localTime);
        if (useAMPM) { h %= 12; if (h == 0) h = 12; }
        int m = minute(localTime);
        sym[0] = (hideZero && h < 10) ? LC_BLANK : LC_DIGITS[h / 10];
        sym[1] = LC_DIGITS[h % 10];
        sym[2] = LC_DIGITS[m / 10];
        sym[3] = LC_DIGITS[m % 10];
      }
      bool sep = separator == 0 || (separator == 2 && (second(localTime) % 2));

      // vilken ruta i layouten varje fysisk LED (0..57) sitter i
      int cell[LC_LED_COUNT_] = {0};
      for (int i = 0; i < LC_W_ * LC_H_; i++) if (LC_MAP[i] >= 0) cell[LC_MAP[i]] = i;

      // fråga WLED vart varje pixel hamnar, så att ledmap/2D-inställningar inte spelar någon roll
      for (unsigned i = 0; i < strip.getLengthTotal(); i++) {
        unsigned p = strip.getMappedPixelIndex(i);
        uint32_t c = 0;
        if (p < LC_LED_COUNT_ && lcCellLit(cell[p] % LC_W_, cell[p] / LC_W_, sym, sep)) {
          c = strip.getPixelColorNoMap(i);
          if (scale < 255) c = RGBW32(R(c) * scale / 255, G(c) * scale / 255, B(c) * scale / 255, W(c) * scale / 255);
        }
        strip.setPixelColor(i, c);
      }
    }

    void addToJsonInfo(JsonObject& root) override {
      JsonObject user = root["u"];
      if (user.isNull()) user = root.createNestedObject("u");
      JsonArray a = user.createNestedArray("Ljussensor");
      a.add(sensor * 3.3f / 4095.0f);
      a.add(" V");
    }

    void addToConfig(JsonObject& root) override {
      JsonObject top = root.createNestedObject("ledclock");
      top["enabled"] = enabled;
      top["hideZero"] = hideZero;
      top["separator"] = separator;
      top["autoBrightness"] = autoBrightness;
      top["minBrightness"] = minBrightness;
    }

    bool readFromConfig(JsonObject& root) override {
      JsonObject top = root["ledclock"];
      if (top.isNull()) {          // första start: NTP på, svensk tid
        ntpEnabled = true;
        currentTimezone = 2;       // CET/CEST
        return false;
      }
      bool ok = true;
      ok &= getJsonValue(top["enabled"], enabled);
      ok &= getJsonValue(top["hideZero"], hideZero);
      ok &= getJsonValue(top["separator"], separator);
      ok &= getJsonValue(top["autoBrightness"], autoBrightness);
      ok &= getJsonValue(top["minBrightness"], minBrightness);
      return ok;
    }

    void appendConfigData(Print& s) override {
      s.print(F("dd=addDropdown('ledclock','separator');"));
      s.print(F("addOption(dd,'På',0);addOption(dd,'Av',1);addOption(dd,'Blinkar',2);"));
    }
};

static LedClockUsermod ledclock_usermod;
REGISTER_USERMOD(ledclock_usermod);
