#include <Arduino.h>

// ---------------------------------------------------------
// 1. CONFIGURACIÓN DE PINES (PROTOBOARD)
// ---------------------------------------------------------
const int LED_LIMON = 2;      // LED Amarillo
const int LED_ZANAHORIA = 3;  // LED Naranja o Rojo
const int LED_PAPA = 4;       // LED Blanco o Verde
const int LED_BASURA = 5;     // (Opcional) LED Azul para "Nada"

// Aquí define los pines de tu sensor RGB (Ejemplo para TCS3200)
#define S0 8
#define S1 9
#define S2 10
#define S3 11
#define sensorOut 12

// ---------------------------------------------------------
// 2. CEREBRO (RED NEURONAL)
// ---------------------------------------------------------

#include "model.h"
const unsigned long SENSOR_TIMEOUT_US = 100000UL;

// ---------------------------------------------------------
// 3. SETUP Y LOOP
// ---------------------------------------------------------

void setup() {
  Serial.begin(9600);
  
  // Configurar LEDs
  pinMode(LED_LIMON, OUTPUT);
  pinMode(LED_ZANAHORIA, OUTPUT);
  pinMode(LED_PAPA, OUTPUT);
  pinMode(LED_BASURA, OUTPUT);

  // Configurar Sensor (Si usas TCS3200)
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);
  
  // Escalar frecuencia al 20% (común para Arduino)
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.println("Sistema Iniciado. Esperando verduras...");
}

void loop() {
  unsigned long r = 0, g = 0, b = 0;

  // --- LEER SENSOR (TCS3200 Lógica Básica) ---
  // ROJO
  digitalWrite(S2, LOW); digitalWrite(S3, LOW);
  r = pulseIn(sensorOut, LOW, SENSOR_TIMEOUT_US);
  delay(20);
  
  // VERDE
  digitalWrite(S2, HIGH); digitalWrite(S3, HIGH);
  g = pulseIn(sensorOut, LOW, SENSOR_TIMEOUT_US);
  delay(20);
  
  // AZUL
  digitalWrite(S2, LOW); digitalWrite(S3, HIGH);
  b = pulseIn(sensorOut, LOW, SENSOR_TIMEOUT_US);
  delay(20);
  // -------------------------------------------

  // Apagamos todos primero
  digitalWrite(LED_LIMON, LOW);
  digitalWrite(LED_ZANAHORIA, LOW);
  digitalWrite(LED_PAPA, LOW);
  digitalWrite(LED_BASURA, LOW);

  // pulseIn devuelve 0 si no recibe un pulso. No clasificar una lectura inválida.
  if (r == 0 || g == 0 || b == 0) {
    Serial.println("Lectura invalida: revisar sensor");
    delay(500);
    return;
  }
  int clase = predecir(r, g, b);

  // Encendemos el correcto
  // 0: Limón, 1: Zanahoria, 2: Papa, 3: Basura
  switch (clase) {
    case 0:
      Serial.println("Detección: LIMÓN");
      digitalWrite(LED_LIMON, HIGH);
      break;
    case 1:
      Serial.println("Detección: ZANAHORIA");
      digitalWrite(LED_ZANAHORIA, HIGH);
      break;
    case 2:
      Serial.println("Detección: PAPA");
      digitalWrite(LED_PAPA, HIGH);
      break;
    case 3:
      Serial.println("Detección: NADA/BASURA");
      digitalWrite(LED_BASURA, HIGH);
      break;
  }
  
  delay(500); // Esperar medio segundo antes de leer de nuevo
}