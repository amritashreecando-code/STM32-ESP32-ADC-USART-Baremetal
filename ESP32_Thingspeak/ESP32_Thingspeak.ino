#include <WiFi.h>
#include <HTTPClient.h>

// ---- WiFi credentials ----
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// ---- ThingSpeak settings ----
const char* thingSpeakServer = "http://api.thingspeak.com/update";
const char* apiKey = "YOUR_WRITE_API_KEY";

unsigned long lastUploadTime = 0;
const unsigned long uploadInterval = 15000; // ThingSpeak free tier needs >=15s between updates

void setup()
{
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);   // RX=16 (from STM32 PA9 / Nucleo D8), TX=17
  Serial2.setTimeout(5000);

  Serial.println("ESP32 ready");

  // Connect to WiFi
  //WiFi.mode(WIFI_STA); (optional: station mode is the default)
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi connected, IP address: ");
  Serial.println(WiFi.localIP());
}

void loop()
{
  // Read a full line ("251\r\n") from STM32 when available
  if (Serial2.available())
  {
    String line = Serial2.readStringUntil('\n');   // reads up to \n, \r stays but trim() removes it
    line.trim();                                    // removes \r and any stray whitespace

    if (line.length() > 0)
    {
      int adcValue = line.toInt();
      Serial.print("ADC Value: ");
      Serial.println(adcValue);

      // Upload to ThingSpeak, respecting the minimum interval
      if (millis() - lastUploadTime > uploadInterval)
      {
        sendToThingSpeak(adcValue);
        lastUploadTime = millis();
      }
    }
  }
}

void sendToThingSpeak(int value)
{
  if (WiFi.status() == WL_CONNECTED)
  {
    HTTPClient http;
    String url = String(thingSpeakServer) + "?api_key=" + apiKey + "&field1=" + String(value);

    http.begin(url);
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0)
    {
      Serial.print("ThingSpeak response code: ");
      Serial.println(httpResponseCode);
    }
    else
    {
      Serial.print("Error sending to ThingSpeak: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  }
  else
  {
    Serial.println("WiFi not connected, skipping upload");
  }
}
