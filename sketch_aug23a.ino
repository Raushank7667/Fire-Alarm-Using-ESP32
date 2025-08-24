#include "DHT.h"

#define DHTPIN 4       // Pin connected to AM2303 (DHT22) data
#define DHTTYPE DHT22  // Sensor type

#define LED_LIGHT 2    // LED1 for steady light (ON during fire)
#define LED_BUZZER 5   // LED2 acts like buzzer (blinking)

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(LED_LIGHT, OUTPUT);
  pinMode(LED_BUZZER, OUTPUT);
}

void loop() {
  float temp = dht.readTemperature(); // in °C
  float hum = dht.readHumidity();     // in %

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Failed to read from AM2303 (DHT22) sensor!");
    return;
  }

  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" °C, Humidity: ");
  Serial.print(hum);
  Serial.println(" %");

  // Fire condition (you can adjust thresholds)
  if (temp > 27 || hum < 20) {
    digitalWrite(LED_LIGHT, HIGH);   // Steady ON
    digitalWrite(LED_BUZZER, HIGH);  // ON
    delay(200);
    digitalWrite(LED_BUZZER, LOW);   // OFF (blink)
    delay(200);
    Serial.println("🔥 Fire Alarm Triggered!");
  } else {
    digitalWrite(LED_LIGHT, LOW);
    digitalWrite(LED_BUZZER, LOW);
  }

  delay(500); // Small delay to stabilize
}
