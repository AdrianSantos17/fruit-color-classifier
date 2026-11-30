#pragma once

// Pesos originales del proyecto. No reentrenados.
// DATOS DEL MODELO ENTRENADO
const float ESCALADOR = 2370.0; // El valor maximo para normalizar
const int INPUTS = 3;
const int HIDDEN = 10;
const int OUTPUTS = 4;

// Pesos W1 (Input -> Hidden)
const float w1[INPUTS][HIDDEN] = {
  {0.000000, -0.022765, -0.801799, -5.100296, 1.923657, 3.749537, -3.890207, -0.819425, 0.000000, 3.088345},
  {0.000000, 4.237272, 3.626222, 3.015762, -5.028689, 2.927627, -3.488577, -2.299625, 0.000000, 2.876003},
  {0.000000, -2.993546, 1.315635, -0.701537, -0.403812, 1.113855, -9.517721, -2.149915, 0.000000, 4.032202},
};

// Bias b1 (Hidden)
const float b1[HIDDEN] = {-0.545739, -0.079569, 0.971212, 0.454696, 1.100221, -0.439770, 0.903958, 0.910554, -0.654517, 0.472101};

// Pesos W2 (Hidden -> Output)
const float w2[HIDDEN][OUTPUTS] = {
  {0.000000, 0.000000, 0.000000, 0.000000},
  {-3.908136, -1.988687, 9.778705, 0.090574},
  {0.439949, 0.016982, -1.650493, -0.162221},
  {-3.221491, 5.177461, -2.505532, -3.264451},
  {-0.503970, -1.544114, 3.094083, -0.427554},
  {-5.391462, 1.329920, -2.220348, 2.820241},
  {-13.922931, -1.673200, 3.813969, 5.836331},
  {-1.123044, 0.665820, 2.422902, -1.104762},
  {0.000000, 0.000000, 0.000000, -0.000000},
  {2.402401, -0.733979, -1.695817, 0.781907},
};

// Bias b2 (Output)
const float b2[OUTPUTS] = {0.707734, 0.410958, -0.050664, -0.380118};
//========================================


// Función de Activación ReLU
inline float relu(float x) {
  return (x > 0) ? x : 0;
}

// Función principal de predicción
inline int predecir(unsigned long r_raw, unsigned long g_raw, unsigned long b_raw) {
  
  // 1. Normalizar Entradas
  float inputs[3];
  inputs[0] = r_raw / ESCALADOR;
  inputs[1] = g_raw / ESCALADOR;
  inputs[2] = b_raw / ESCALADOR;

  float hidden[HIDDEN];
  float outputs[OUTPUTS];

  // 2. Capa Oculta (Matemática: Inputs * w1 + b1)
  for (int i = 0; i < HIDDEN; i++) {
    float suma = b1[i];
    for (int j = 0; j < INPUTS; j++) {
      suma += inputs[j] * w1[j][i];
    }
    hidden[i] = relu(suma);
  }

  // 3. Capa de Salida (Matemática: Hidden * w2 + b2)
  for (int i = 0; i < OUTPUTS; i++) {
    float suma = b2[i];
    for (int j = 0; j < HIDDEN; j++) {
      suma += hidden[j] * w2[j][i];
    }
    outputs[i] = suma;
  }

  // 4. Encontrar el ganador (Argmax)
  int ganador = 0;
  float puntaje_max = outputs[0];
  
  for (int i = 1; i < OUTPUTS; i++) {
    if (outputs[i] > puntaje_max) {
      puntaje_max = outputs[i];
      ganador = i;
    }
  }
  return ganador;
}

