#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_SGP30.h>
#include <SparkFun_SCD30_Arduino_Library.h>
#include <Adafruit_BMP280.h>
#include <DHT.h>

// OLED display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Sensors
Adafruit_SGP30 sgp;
SCD30 scd30;
Adafruit_BMP280 bmp;

// DHT11
#define DHTPIN 13    // GPIO 13 for DHT11
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Sensor status flags
bool bmp280_ok = false;
bool sgp30_ok = false;
bool scd30_ok = false;
bool dht11_ok = false;

void setup() {
  Serial.begin(115200);
  Serial.println("Starting setup");

  Wire.begin(21, 22); // SDA, SCL for ESP32
  Wire.setTimeout(10000); // 10 second timeout for I2C during tests

  Serial.println("Wire initialized");

  // I2C Scanner
  Serial.println("Scanning I2C devices...");
  int found = 0;
  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found I2C device at 0x");
      Serial.println(address, HEX);
      found++;
    }
  }
  Serial.printf("I2C scan complete. Found %d devices.\n", found);

  // Initialize OLED
  Serial.println("Initializing OLED");
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
  } else {
    Serial.println("SSD1306 OK");
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.printf("I2C scan done\nFound: %d devices", found);
    display.display();
  }
  delay(3000);

  // Test BMP280
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Testing BMP280...");
  display.display();
  Serial.println("Testing BMP280...");
  delay(100);
  unsigned long start = millis();
  bool bmp280_test = false;
  while (millis() - start < 5000) {
    if (bmp.begin(0x76)) {  // lub 0x77
      bmp280_test = true;
      break;
    }
    delay(100);
  }
  display.clearDisplay();
  display.setCursor(0, 0);
  if (bmp280_test) {
    display.println("BMP280 OK");
    bmp280_ok = true;
    Serial.println("BMP280 OK");
  } else {
    display.println("BMP280 FAIL");
    Serial.println("BMP280 FAIL");
  }
  display.display();
  delay(2000);

  // Test SGP30
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Testing SGP30...");
  display.display();
  Serial.println("Testing SGP30...");
  delay(100);
  start = millis();
  bool sgp30_test = false;
  while (millis() - start < 5000) {
    if (sgp.begin()) {
      sgp30_test = true;
      break;
    }
    delay(100);
  }
  display.clearDisplay();
  display.setCursor(0, 0);
  if (sgp30_test) {
    display.println("SGP30 OK");
    sgp30_ok = true;
    Serial.println("SGP30 OK");
  } else {
    display.println("SGP30 FAIL");
    Serial.println("SGP30 FAIL");
  }
  display.display();
  delay(2000);

  // Test SCD30
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Testing SCD30...");
  display.display();
  Serial.println("Testing SCD30...");
  delay(100);
  start = millis();
  bool scd30_test = false;
  while (millis() - start < 5000) {
    if (scd30.begin()) {
      scd30_test = true;
      break;
    }
    delay(100);
  }
  display.clearDisplay();
  display.setCursor(0, 0);
  if (scd30_test) {
    display.println("SCD30 OK");
    scd30_ok = true;
    Serial.println("SCD30 OK");
  } else {
    display.println("SCD30 FAIL");
    Serial.println("SCD30 FAIL");
  }
  display.display();
  delay(2000);

  // Test DHT22
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Testing DHT22...");
  display.display();
  Serial.println("Testing DHT22...");
  dht.begin();
  delay(100);
  float test_temp = dht.readTemperature();
  float test_hum = dht.readHumidity();
  display.clearDisplay();
  display.setCursor(0, 0);
  if (!isnan(test_temp) && !isnan(test_hum)) {
    display.println("DHT11 OK");
    dht11_ok = true;
    Serial.println("DHT11 OK");
  } else {
    display.println("DHT11 FAIL");
    Serial.println("DHT11 FAIL");
  }
  display.display();
  delay(2000);

  // Set timeout back to 3s for normal operation
  Wire.setTimeout(3000);

  Serial.println("Setup complete");
}

void loop() {
  Serial.println("Starting sensor readings...");

  float pressure = 0.0;
  if (bmp280_ok) {
    Serial.println("Reading BMP280...");
    pressure = bmp.readPressure() / 100.0;  // hPa
    Serial.printf("BMP280: Pressure %.1f hPa\n", pressure);
  }

  int tvoc = 0;
  int eco2 = 0;
  if (sgp30_ok) {
    Serial.println("Reading SGP30...");
    if (sgp.IAQmeasure()) {
      tvoc = sgp.TVOC;
      eco2 = sgp.eCO2;
      Serial.printf("SGP30: TVOC %d ppb, eCO2 %d ppm\n", tvoc, eco2);
    } else {
      Serial.println("SGP30 measurement failed");
    }
  }

  float co2 = 0.0;
  if (scd30_ok) {
    Serial.println("Reading SCD30...");
    if (scd30.dataAvailable()) {
      co2 = scd30.getCO2();
      Serial.printf("SCD30: CO2 %.0f ppm\n", co2);
    } else {
      Serial.println("SCD30 data not available");
    }
  }

  float dht_temp = 0.0;
  float dht_hum = 0.0;
  if (dht11_ok) {
    Serial.println("Reading DHT22...");
    dht_temp = dht.readTemperature();
    dht_hum = dht.readHumidity();
    if (isnan(dht_temp) || isnan(dht_hum)) {
      Serial.println("Failed to read from DHT22");
      dht_temp = 0.0;
      dht_hum = 0.0;
    } else {
      Serial.printf("DHT22: Temp %.1f C, Hum %.1f %%\n", dht_temp, dht_hum);
    }
  }

  // Display on OLED
  display.clearDisplay();
  display.setCursor(0, 0);
  display.printf("Temp: %.1f C\n", dht_temp);
  display.printf("Hum: %.1f %%\n", dht_hum);
  display.printf("TVOC: %d ppb\n", tvoc);
  display.printf("eCO2: %d ppm\n", eco2);
  display.printf("CO2: %.0f ppm\n", co2);
  display.printf("Press: %.1f hPa", pressure);
  display.display();

  // Print to Serial
  Serial.printf("DHT T: %.1f C, DHT H: %.1f %%, TVOC: %d ppb, eCO2: %d ppm, CO2: %.0f ppm, Press: %.1f hPa\n", dht_temp, dht_hum, tvoc, eco2, co2, pressure);

  delay(2000);
}