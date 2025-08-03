#include <WiFi.h>
#include <SPIFFS.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "ESP32-AP";
const char* password = "12345678";

AsyncWebServer server(80);

// Variables to store data
String set_interval = "";
int water_level = 0, signal_quality = 0, battery_voltage = 0;

void notFound(AsyncWebServerRequest *request) {
  request->send(404, "text/plain", "Not found");
}

void saveIntervalToFile(const String& interval) {
  File file = SPIFFS.open("/interval.txt", FILE_WRITE);
  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }
  file.print(interval);
  file.close();
  Serial.println("Interval saved: " + interval);
}

String readIntervalFromFile() {
  if (!SPIFFS.exists("/interval.txt")) {
    Serial.println("No saved interval file");
    return "No Input";
  }

  File file = SPIFFS.open("/interval.txt");
  if (!file) {
    Serial.println("Failed to open interval file");
    return "No Input";
  }

  String content = file.readString();
  file.close();
  Serial.println("Loaded interval: " + content);
  return content;
}


void setup() {
  Serial.begin(115200);

  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS Mount Failed");
    return;
  }
  set_interval = readIntervalFromFile(); // Load previous interval

  // Serve static files from SPIFFS
  server.serveStatic("/", SPIFFS, "/").setDefaultFile("index.html");

  // Handle input POST
  server.on("/submit", HTTP_POST, [](AsyncWebServerRequest *request) {
    if (request->hasParam("inputField", true)) {
      set_interval = request->getParam("inputField", true)->value();
      Serial.println("Input Received: " + set_interval);
      saveIntervalToFile(set_interval);  // Save to SPIFFS
    }
    request->send(200, "text/plain", "OK");
  });

  // Handle data fetch (AJAX)
  server.on("/data", HTTP_GET, [](AsyncWebServerRequest *request) {
    String json = "{";
    json += "\"box1\":" + String(water_level) + ",";
    json += "\"box2\":" + String(signal_quality) + ",";
    json += "\"box3\":" + String(battery_voltage) + ",";
    json += "\"input\":\"" + set_interval + "\"}";
    request->send(200, "application/json", json);
  });

  server.onNotFound(notFound);
  server.begin();
}

void loop() {
  // Simulate values changing over time
  water_level++;
  signal_quality += 2;
  battery_voltage += 3;
  delay(1000);
}
