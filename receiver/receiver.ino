#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>

const char* ssid = "NAMA_WIFI";
const char* password = "PASSWORD_WIFI";
const char* server = "https://DOMAIN_ANDA/get_data.php";

WiFiClientSecure client;

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);

  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung!");

  client.setInsecure();
}

void loop() {
  if (Serial.available()) {
    String receivedData = Serial.readStringUntil('\n');
    sendDataToServer(receivedData);
  }
}

void sendDataToServer(String data) {
  int tdsIndex = data.indexOf("TDS:");
  int phIndex = data.indexOf(",pH:");

  if (tdsIndex != -1 && phIndex != -1) {
    String tdsValue = data.substring(tdsIndex + 4, phIndex);
    String phValue = data.substring(phIndex + 4);

    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient https;
      https.begin(client, server);
      https.addHeader("Content-Type", "application/x-www-form-urlencoded");

      String postData = "tds=" + tdsValue + "&ph=" + phValue;

      int httpResponseCode = https.POST(postData);
      Serial.println("Mengirim Data: " + postData);
      Serial.println("Respon Server: " + String(httpResponseCode));

      https.end();
    }
  }
}
