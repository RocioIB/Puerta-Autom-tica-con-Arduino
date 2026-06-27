#include <Arduino.h>

// Pines Motor (L298N)
const uint8_t PIN_IN1 = 8;
const uint8_t PIN_IN2 = 9;
const uint8_t PIN_ENA = 10;

// LEDs
const uint8_t LED_ROJO  = 3;
const uint8_t LED_VERDE = 4;

// Sensor PIR
const uint8_t PIN_PIR = 2;

// Sensor Ultrasonico
const uint8_t PIN_TRIG = 6;
const uint8_t PIN_ECHO = 7;

// Variables para controlar sentido
bool sentido = true; // true = adelante, false = atrás
bool movimientoAnterior = LOW;

// Motor
void motorStop() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
  analogWrite(PIN_ENA, 0);
}

void motorForward() {
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  analogWrite(PIN_ENA, 200);
}

void motorBackward() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  analogWrite(PIN_ENA, 200);
}

// Medir distancia
long medirDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duracion = pulseIn(PIN_ECHO, HIGH, 30000);
  long distancia = duracion * 0.034 / 2;
  if(distancia == 0) distancia = 999; // Evita errores
  return distancia;
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_ENA, OUTPUT);
  motorStop();

  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);

  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  // LEDs iniciales
  digitalWrite(LED_ROJO, HIGH);
  digitalWrite(LED_VERDE, LOW);
}

void loop() {
  bool movimiento = digitalRead(PIN_PIR);
  long distancia = medirDistancia();

  // Detectar cambio de estado (nuevo movimiento)
  if (movimiento && !movimientoAnterior) {
    // Cambiar sentido
    sentido = !sentido;
  }

  movimientoAnterior = movimiento;

  // Control del motor con seguridad de distancia
  if (movimiento) {
    if (distancia > 15) { // Solo gira si no hay objeto cerca
      if (sentido) {
        motorForward();
        digitalWrite(LED_VERDE, HIGH);
        digitalWrite(LED_ROJO, LOW);
        Serial.println("Giro hacia adelante");
      } else {
        motorBackward();
        digitalWrite(LED_VERDE, LOW);
        digitalWrite(LED_ROJO, HIGH);
        Serial.println("Giro hacia atrás");
      }
    } else {
      motorStop();
      digitalWrite(LED_ROJO, HIGH);
      digitalWrite(LED_VERDE, LOW);
      Serial.println("Objeto detectado! Motor detenido por seguridad.");
    }
  } else {
    motorStop();
  }

  // Debug
  Serial.print("Movimiento: "); Serial.print(movimiento);
  Serial.print(" | Distancia: "); Serial.println(distancia);

  delay(100);
}
