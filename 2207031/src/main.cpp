#define BLYNK_TEMPLATE_ID   "TMPL6rksFWBLC"
#define BLYNK_TEMPLATE_NAME "TempMonitor 2207031"
#define BLYNK_AUTH_TOKEN    "d3UXcIYiJq5LTvdnsslcedICXGxDdYRg"

#define DHTPIN  4
#define DHTTYPE DHT22
#define RELAY_PIN 26

#define TEMP_THRESHOLD     28.0   // °C 
#define HUMIDITY_THRESHOLD 60.0   // %                                        Roll:2207031

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// Blynk app controls relay via V2
BLYNK_WRITE(V2) {
  int relayState = param.asInt();
  digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
}

void sendSensorData() {
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) return;

  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, hum);

  Serial.print("Temperature: "); Serial.print(temp); Serial.println(" °C");
  Serial.print("Humidity: ");    Serial.print(hum);  Serial.println(" %");

  // logic
  bool fanShouldBeOn = (temp >= 28.0 && hum >= 60.0) || (temp >= 35.0);

  if (fanShouldBeOn) {
    digitalWrite(RELAY_PIN, HIGH);
    Blynk.virtualWrite(V2, 1);
    Serial.println("Fan: ON");
  } else {
    digitalWrite(RELAY_PIN, LOW);   
    Blynk.virtualWrite(V2, 0);     
    Serial.println("Fan: OFF");
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(2000L, sendSensorData);
  Serial.println("Device: TempMonitor | Roll: 2207031");
}

void loop() {
  Blynk.run();
  timer.run();
}