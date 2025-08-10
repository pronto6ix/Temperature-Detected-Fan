#include <dht.h>


#define DHT11_PIN 7        // DHT11 data pin
#define ENABLE 5         // L298N ENA (PWM-capable pin)
#define DIRA   3         // L298N IN1
#define DIRB   4         // L298N IN2

// Fan temperature control
const float ON_TEMP  = 23.0;   // turn fan on at/above 23°C
const float HYST     = 1.0;    // turn off when <= 22°C (23 - 1)
const uint8_t FAN_PWM = 200;   // 0..255 fan speed when ON

dht DHT;
bool fanOn = false;

void setup() {
  Serial.begin(9600);

  pinMode(ENABLE, OUTPUT);
  pinMode(DIRA,   OUTPUT);
  pinMode(DIRB,   OUTPUT);

  // Default: fan off
  analogWrite(ENABLE, 0);
  digitalWrite(DIRA, LOW);
  digitalWrite(DIRB, LOW);

  Serial.println("DHT11 + Fan controller");
}

void setFan(bool on) {
  if (on) {
    // pick one direction (a fan doesn’t need reverse)
    digitalWrite(DIRA, HIGH);
    digitalWrite(DIRB, LOW);
    analogWrite(ENABLE, FAN_PWM);
  } else {
    analogWrite(ENABLE, 0);
    digitalWrite(DIRA, LOW);
    digitalWrite(DIRB, LOW);
  }
  fanOn = on;
}

void loop() {
  // Read DHT11 (no status codes; simple plausibility guard)
  int chk = DHT.read11(DHT11_PIN);
  float h = DHT.humidity;
  float t = DHT.temperature;

  if (isnan(t) || t == 255.0) {
    Serial.println("Bad DHT read; keeping last fan state.");
  } else {
    // Hysteresis: ON at >=25, OFF at <=24
    if (!fanOn && t >= ON_TEMP)          setFan(true);
    else if (fanOn && t <= ON_TEMP-HYST) setFan(false);
  }

  // Debug output
  Serial.print("Temp: "); Serial.print(t); Serial.print(" °C  ");
  Serial.print("Hum: ");  Serial.print(h); Serial.print(" %  ");
  Serial.print("Fan: ");  Serial.println(fanOn ? "ON" : "OFF");

  delay(2000); // DHT11 needs >= 2s between reads
}