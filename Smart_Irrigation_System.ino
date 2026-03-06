#include <WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -------- WIFI --------
const char* ssid = "VJP";
const char* password = "11223344";

// -------- THINGSPEAK --------
unsigned long channelID = 3279216;
const char* writeAPIKey = "2N6THI5J8X92KL8L";

WiFiClient client;

// -------- SENSOR PINS --------
#define SOIL_PIN 34
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// -------- OLED --------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  dht.begin();
  Wire.begin(21,22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  ThingSpeak.begin(client);
}

void loop() {

  int soilValue = analogRead(SOIL_PIN);
  int soilPercent = map(soilValue, 4095, 1500, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // OLED Display
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);

  display.print("Temp: ");
  display.print(temp);
  display.println(" C");

  display.print("Hum: ");
  display.print(hum);
  display.println(" %");

  display.print("Soil: ");
  display.print(soilPercent);
  display.println(" %");

  display.display();

  // Serial
  Serial.print("Uploading to ThingSpeak... ");

  ThingSpeak.setField(1, soilPercent);
  ThingSpeak.setField(2, temp);
  ThingSpeak.setField(3, hum);

  int status = ThingSpeak.writeFields(channelID, writeAPIKey);

  if(status == 200){
    Serial.println("Success!");
  } else {
    Serial.println("Failed");
  }

  delay(20000); // minimum 15 sec required
}