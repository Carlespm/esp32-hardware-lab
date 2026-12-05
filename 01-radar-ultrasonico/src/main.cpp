#include <Arduino.h>

const int TRIG_PIN = 5;
const int ECHO_PIN = 18;
const int BUZZER_PIN = 19;
const int LED_PIN = 21;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // Enviar pulso ultrasónico de 10 microsegundos
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Medir tiempo de retorno (timeout de 30 ms)
  long duracion = pulseIn(ECHO_PIN, HIGH, 30000);
  float distanciaCm = (duracion * 0.0343) / 2.0;

  if (duracion == 0) {
    Serial.println("Fuera de rango");
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
    return;
  }

  Serial.print("Distancia: ");
  Serial.print(distanciaCm);
  Serial.println(" cm");

  // Alerta progresiva por debajo de 30 cm
  if (distanciaCm < 30.0) {
    int pausa = map((long)distanciaCm, 3, 30, 40, 400);
    pausa = constrain(pausa, 40, 400);

    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(60);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    delay(pausa);
  } else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    delay(150);
  }
}