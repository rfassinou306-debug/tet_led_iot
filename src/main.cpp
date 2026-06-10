#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ================= WIFI =================
/*const char* ssid = "youpilab_fibre 2G";
const char* password = "Washingi_loV3_yl2025Fibre#Cit1";*/
const char* ssid = "REDMI15C";
const char* password = "12345678";
// ================= API =================
const String BASE_URL = "https://iot.youpilab.com/api";
const String APP_ID   = "led30884";
const String APP_KEY  = "65f2b7bc";

// ================= LED =================
#define LED_PIN 2

void setup_wifi()
{
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connecté");
}

// ================= LECTURE API =================
void checkControls()
{
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;

  String url = BASE_URL + "/controls/get?APP_ID=" + APP_ID + "&APP_KEY=" + APP_KEY;

  http.begin(url);

  int code = http.GET();

  if (code == 200)
  {
    String payload = http.getString();
    Serial.println(payload);

    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error)
    {
      JsonArray arr = doc.as<JsonArray>();

      String lastValue = "";

      for (JsonVariant v : arr)
      {
        lastValue = v.as<String>();
      }

      Serial.println("Etat: " + lastValue);

      if (lastValue == "1")
      {
        digitalWrite(LED_PIN, HIGH);
        Serial.println("LED ON");
      }
      else if (lastValue == "0")
      {
        digitalWrite(LED_PIN, LOW);
        Serial.println("LED OFF");
      }
    }
  }

  http.end();
}

// ================= SETUP =================
void setup()
{
  setup_wifi();
}

// ================= LOOP =================
void loop()
{
  checkControls();
  delay(500);
}