// Pines del sensor TCS230
#define S0 8
#define S1 9
#define S2 10
#define S3 11
#define sensorOut 12

unsigned long redPW, greenPW, bluePW;

unsigned long tiempoInicio;
const unsigned long DURACION = 300000; // 5 minutos (300,000 ms)

void setup() {
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  // Escalado al 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.begin(9600);
  delay(500);  // Estabilización

  Serial.println("R,G,B"); // encabezado CSV

  tiempoInicio = millis();
}

void loop() {

  if (millis() - tiempoInicio <= DURACION) {

    redPW = getRedPW();
    delay(150);

    greenPW = getGreenPW();
    delay(150);

    bluePW = getBluePW();
    delay(150);

    if (redPW == 0 || greenPW == 0 || bluePW == 0) return;

    // Imprime en formato CSV
    Serial.print(redPW);
    Serial.print(",");
    Serial.print(greenPW);
    Serial.print(",");
    Serial.println(bluePW);
  }
  else {
    Serial.println("FIN");
    while (true) {
      // Detener programa
    }
  }
}

// =======================
// Funciones del sensor
// =======================

unsigned long getRedPW() {
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  return pulseIn(sensorOut, LOW, 100000); // timeout para evitar bloqueos
}

unsigned long getGreenPW() {
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  return pulseIn(sensorOut, LOW, 100000);
}

unsigned long getBluePW() {
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  return pulseIn(sensorOut, LOW, 100000);
}
