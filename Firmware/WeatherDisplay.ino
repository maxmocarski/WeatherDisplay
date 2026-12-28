/*
  Weather Display v0.1
  ESP32-S3-Zero
  MSP4031 - ST7796S / FT6336U
  AHT20 + LD2410C

  Touch controls only
*/

#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <Adafruit_AHTX0.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <Wire.h>
#include <Preferences.h>
#include <time.h>
#include <esp_http_client.h>
#include <esp_crt_bundle.h>

// ---------------- WIFI ----------------

//------------------CHANGE ME!!!---------
const char* WIFI_NAME = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// This is for Fairfield area - Bridgeport weather station
const char* WEATHER_URL =
  "https://api.weather.gov/stations/KBDR/observations/latest";

const char* TIME_ZONE =
  "EST5EDT,M3.2.0/2,M11.1.0/2";

// ---------------- PINS ----------------

#define LCD_CS    10
#define LCD_RST    7
#define LCD_DC     9
#define LCD_MOSI  11
#define LCD_SCK   13
#define LCD_BL    12

#define TOUCH_SDA  4
#define TOUCH_SCL  5
#define TOUCH_ADDR 0x38

#define AHT_SDA    1
#define AHT_SCL    2

#define RADAR_PIN 44

// Reserved for future audio support
#define AUDIO_BCLK  6
#define AUDIO_LRC   8
#define AUDIO_DIN  43

// ---------------- DISPLAY ----------------

Arduino_ESP32SPI bus(
  LCD_DC, LCD_CS, LCD_SCK, LCD_MOSI, -1
);

Arduino_ST7796 display(
  &bus, LCD_RST, 1, true
);

Adafruit_AHTX0 aht;
Preferences settings;

// ---------------- COLORS ----------------

const uint16_t BG      = 0x0000;
const uint16_t TEXT    = 0xDEFB;
const uint16_t MUTED   = 0x8410;
const uint16_t DIVIDER = 0x2945;
const uint16_t INDOOR  = 0xE5D0;
const uint16_t OUTDOOR = 0x8D7B;

// ---------------- SETTINGS ----------------

const int brightnessLevels[] = {35, 75, 125, 190};
const int idleBrightness = 6;

const unsigned long DIM_DELAY = 30000;
const unsigned long SENSOR_INTERVAL = 5000;
const unsigned long WEATHER_INTERVAL = 600000;

int brightnessIndex = 1;
int currentBrightness = 0;

bool fahrenheit = true;
bool sensorReady = false;

// ---------------- DATA ----------------

float indoorTemp = NAN;
float indoorHumidity = NAN;
float outdoorTemp = NAN;

String conditions = "Waiting for weather";

unsigned long lastPresence = 0;
unsigned long lastSensor = 0;
unsigned long lastScreen = 0;
unsigned long lastFade = 0;
unsigned long lastWeather = 0;
unsigned long lastReconnect = 0;

bool receivedWeather = false;

struct WeatherData {
  float temperature;
  char description[48];
};

QueueHandle_t weatherQueue;

// ---------------- TEMPERATURE ----------------

float convertTemp(float celsius) {
  if (fahrenheit) {
    return celsius * 1.8f + 32.0f;
  }

  return celsius;
}

String temperatureText(float value) {
  if (isnan(value)) return "--";

  return String((int)roundf(convertTemp(value)));
}

// ---------------- DRAWING ----------------

// Redraw a field only when its value changes.
// This reduces flickering.

String oldFields[12];

void drawField(
  int id,
  int centerX,
  int y,
  int width,
  int fontSize,
  uint16_t color,
  String value
) {
  if (oldFields[id] == value) return;

  oldFields[id] = value;

  display.fillRect(
    centerX - width / 2,
    y,
    width,
    fontSize * 8,
    BG
  );

  int textWidth = value.length() * 6 * fontSize;

  display.setTextSize(fontSize);
  display.setTextColor(color);
  display.setCursor(centerX - textWidth / 2, y);
  display.print(value);
}

void drawLayout() {
  display.fillScreen(BG);
  display.setTextWrap(false);

  display.drawFastHLine(20, 92, 440, DIVIDER);
  display.drawFastVLine(240, 110, 135, DIVIDER);
  display.drawFastHLine(20, 258, 440, DIVIDER);

  drawField(0, 120, 110, 220, 2, MUTED, "INDOOR");
  drawField(1, 360, 110, 220, 2, MUTED, "OUTDOOR");
}

// ---------------- CLOCK ----------------

void updateClock() {
  struct tm timeInfo;

  if (!getLocalTime(&timeInfo, 0)) {
    drawField(2, 240, 10, 460, 6, TEXT, "--:--");
    drawField(3, 240, 66, 460, 2, MUTED,
              "Waiting for time");
    return;
  }

  char clockText[16];
  char dateText[40];

  strftime(clockText, sizeof(clockText),
           "%I:%M %p", &timeInfo);

  strftime(dateText, sizeof(dateText),
           "%A, %B %d", &timeInfo);

  String clockString = clockText;

  if (clockString.startsWith("0")) {
    clockString.remove(0, 1);
  }

  drawField(2, 240, 10, 460, 6, TEXT, clockString);
  drawField(3, 240, 66, 460, 2, MUTED, dateText);
}

// ---------------- INDOOR SENSOR ----------------

void readIndoorSensor() {
  if (!sensorReady) {
    sensorReady = aht.begin(&Wire);
  }

  if (!sensorReady) {
    indoorTemp = NAN;
    indoorHumidity = NAN;

    Serial.println("AHT20 not detected");
    return;
  }

  sensors_event_t humidity;
  sensors_event_t temperature;

  if (aht.getEvent(&humidity, &temperature)) {
    indoorTemp = temperature.temperature;
    indoorHumidity = humidity.relative_humidity;
  } else {
    indoorTemp = NAN;
    indoorHumidity = NAN;
    sensorReady = false;
  }
}

// ---------------- WEATHER ----------------

bool downloadWeather() {
  esp_http_client_config_t config = {};

  config.url = WEATHER_URL;
  config.timeout_ms = 10000;
  config.crt_bundle_attach = esp_crt_bundle_attach;
  config.user_agent = "FairfieldWeatherDisplay/0.1";

  esp_http_client_handle_t client =
    esp_http_client_init(&config);

  if (!client) return false;

  esp_http_client_set_header(
    client, "Accept", "application/geo+json"
  );

  static char response[16384];
  int length = 0;

  if (esp_http_client_open(client, 0) == ESP_OK) {
    esp_http_client_fetch_headers(client);

    int status = esp_http_client_get_status_code(client);

    if (status == 200) {
      length = esp_http_client_read_response(
        client, response, sizeof(response) - 1
      );
    } else {
      Serial.printf("Weather HTTP error: %d\n", status);
    }

    esp_http_client_close(client);
  }

  esp_http_client_cleanup(client);

  if (length <= 0) return false;

  response[length] = '\0';

  JsonDocument filter;
  filter["properties"]["temperature"]["value"] = true;
  filter["properties"]["textDescription"] = true;

  JsonDocument doc;

  DeserializationError error = deserializeJson(
    doc, response, DeserializationOption::Filter(filter)
  );

  if (error) return false;

  JsonVariant temp =
    doc["properties"]["temperature"]["value"];

  if (temp.isNull()) return false;

  WeatherData result;

  result.temperature = temp.as<float>();

  const char* description =
    doc["properties"]["textDescription"] |
    "Conditions unavailable";

  snprintf(
    result.description,
    sizeof(result.description),
    "%s",
    description
  );

  xQueueOverwrite(weatherQueue, &result);

  Serial.println("Weather updated");

  return true;
}

// Weather runs separately so the screen
// remains responsive during downloads.

void weatherTask(void* parameter) {
  while (true) {
    if (WiFi.status() == WL_CONNECTED &&
        time(nullptr) > 1700000000) {

      bool success = downloadWeather();

      vTaskDelay(pdMS_TO_TICKS(
        success ? WEATHER_INTERVAL : 60000
      ));

    } else {
      vTaskDelay(pdMS_TO_TICKS(3000));
    }
  }
}

// ---------------- TOUCHSCREEN ----------------

bool touchingScreen() {
  Wire1.beginTransmission(TOUCH_ADDR);

  // FT6336U number of touch points
  Wire1.write(0x02);

  if (Wire1.endTransmission(false) != 0) {
    return false;
  }

  if (Wire1.requestFrom(
        (uint8_t)TOUCH_ADDR, (size_t)1
      ) != 1) {
    return false;
  }

  int points = Wire1.read() & 0x0F;

  return points == 1 || points == 2;
}

void handleTouch() {
  static bool pressed = false;
  static bool held = false;
  static bool wakeOnly = false;

  static unsigned long pressTime = 0;
  static unsigned long lastTouch = 0;

  unsigned long now = millis();
  bool touched = touchingScreen();

  if (touched) {
    lastTouch = now;

    if (!pressed) {
      pressed = true;
      held = false;
      pressTime = now;

      // First touch wakes a dimmed screen.
      wakeOnly = currentBrightness <= idleBrightness + 2;
    }

    lastPresence = now;

    // Long press changes brightness.
    if (!held && !wakeOnly &&
        now - pressTime >= 800) {

      brightnessIndex = (brightnessIndex + 1) % 4;

      settings.putInt("brightness", brightnessIndex);

      held = true;

      Serial.printf(
        "Brightness level: %d\n",
        brightnessIndex + 1
      );
    }
  }

  // Short tap changes temperature units.
  if (pressed && !touched &&
      now - lastTouch > 60) {

    if (!held && !wakeOnly &&
        now - pressTime >= 80) {

      fahrenheit = !fahrenheit;
      settings.putBool("fahrenheit", fahrenheit);
    }

    pressed = false;
  }
}

// ---------------- PRESENCE RADAR ----------------

void updateBrightness() {
  unsigned long now = millis();

  if (digitalRead(RADAR_PIN) == HIGH) {
    lastPresence = now;
  }

  int targetBrightness;

  if (now - lastPresence < DIM_DELAY) {
    targetBrightness = brightnessLevels[brightnessIndex];
  } else {
    targetBrightness = idleBrightness;
  }

  if (now - lastFade < 8) return;

  lastFade = now;

  // Smooth backlight transitions.
  if (currentBrightness < targetBrightness) {
    currentBrightness = min(
      currentBrightness + 3, targetBrightness
    );
  } else if (currentBrightness > targetBrightness) {
    currentBrightness = max(
      currentBrightness - 1, targetBrightness
    );
  } else {
    return;
  }

  ledcWrite(LCD_BL, currentBrightness);
}

// ---------------- MAIN DISPLAY ----------------

void updateScreen() {
  updateClock();

  String unit = fahrenheit ? "F" : "C";

  String inside = temperatureText(indoorTemp);
  String outside = temperatureText(outdoorTemp);

  drawField(
    4, 120, 145, 220,
    inside.length() > 3 ? 7 : 9,
    INDOOR, inside
  );

  drawField(
    5, 360, 145, 220,
    outside.length() > 3 ? 7 : 9,
    OUTDOOR, outside
  );

  String humidityText;

  if (isnan(indoorHumidity)) {
    humidityText = "Sensor offline";
  } else {
    humidityText =
      String((int)roundf(indoorHumidity)) +
      "% humidity";
  }

  drawField(
    6, 120, 228, 220, 2, MUTED, humidityText
  );

  drawField(
    7, 360, 228, 220, 2, MUTED, "Bridgeport"
  );

  String weatherText = conditions;

  if (WiFi.status() != WL_CONNECTED) {
    weatherText = "WiFi disconnected";
  } else if (receivedWeather &&
             millis() - lastWeather > 1800000UL) {
    weatherText = "Weather update overdue";
  }

  if (weatherText.length() > 36) {
    weatherText = weatherText.substring(0, 33) + "...";
  }

  drawField(
    8, 240, 272, 460, 2, TEXT, weatherText
  );

  String footer = "Units " + unit +
    "   Brightness " +
    String(brightnessIndex + 1) + "/4";

  drawField(
    9, 240, 303, 460, 1, MUTED, footer
  );
}

// ---------------- SETUP ----------------

void setup() {
  Serial.begin(115200);

  settings.begin("weather", false);

  fahrenheit = settings.getBool("fahrenheit", true);

  brightnessIndex = constrain(
    settings.getInt("brightness", 1), 0, 3
  );

  pinMode(RADAR_PIN, INPUT_PULLDOWN);

  // Backlight PWM
  ledcAttach(LCD_BL, 5000, 8);
  ledcWrite(LCD_BL, 0);

  // Display and touch share a reset pin.
  display.begin(20000000, SPI_MODE0);
  drawLayout();

  delay(200);

  // Indoor sensor bus
  Wire.begin(AHT_SDA, AHT_SCL, 100000);

  // Separate touchscreen bus
  Wire1.begin(TOUCH_SDA, TOUCH_SCL, 100000);

  Wire1.beginTransmission(TOUCH_ADDR);

  if (Wire1.endTransmission() == 0) {
    Serial.println("Touchscreen detected");
  } else {
    Serial.println("Touchscreen not detected");
  }

  readIndoorSensor();

  lastSensor = millis();
  lastPresence = millis();

  // Connect without blocking startup.
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);

  configTzTime(
    TIME_ZONE,
    "pool.ntp.org",
    "time.nist.gov"
  );

  weatherQueue = xQueueCreate(1, sizeof(WeatherData));

  if (weatherQueue) {
    xTaskCreate(
      weatherTask,
      "Weather",
      12288,
      nullptr,
      1,
      nullptr
    );
  }

  updateScreen();

  Serial.println("Weather display started");
}

// ---------------- MAIN LOOP ----------------

void loop() {
  unsigned long now = millis();

  handleTouch();
  updateBrightness();

  if (now - lastSensor >= SENSOR_INTERVAL) {
    lastSensor = now;
    readIndoorSensor();
  }

  if (weatherQueue) {
    WeatherData data;

    if (xQueueReceive(weatherQueue, &data, 0)) {
      outdoorTemp = data.temperature;
      conditions = data.description;
      receivedWeather = true;
      lastWeather = millis();
    }
  }

  if (WiFi.status() != WL_CONNECTED &&
      now - lastReconnect >= 30000) {

    lastReconnect = now;
    WiFi.reconnect();
  }

  if (now - lastScreen >= 300) {
    lastScreen = now;
    updateScreen();
  }

  delay(10);
}
