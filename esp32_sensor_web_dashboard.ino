#include <WiFi.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const int sensorPin = 34;
WiFiServer server(80);

String page(int reading) {
  String html = "<!doctype html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<style>body{font-family:system-ui;background:#eef6f0;padding:2rem}.card{max-width:420px;background:white;padding:1.5rem;border-radius:16px}.value{font-size:3rem;color:#28734d}</style></head><body>";
  html += "<main class='card'><h1>ESP32 Sensor Dashboard</h1><p>Live analog reading</p><div class='value'>" + String(reading) + "</div><p>Refresh the page for a new value.</p></main></body></html>";
  return html;
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;
  while (client.connected() && !client.available()) delay(1);
  while (client.available()) client.read();
  int reading = analogRead(sensorPin);
  String response = page(reading);
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();
  client.print(response);
  delay(1);
  client.stop();
}