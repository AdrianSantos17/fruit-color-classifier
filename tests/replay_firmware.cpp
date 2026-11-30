// Host-side check of the exact C++ inference code (not an Arduino build).
#include <iostream>
#include "../firmware/fruit_classifier/model.h"
int main() {
  unsigned long r, g, b;
  while (std::cin >> r >> g >> b) std::cout << predecir(r,g,b) << '\n';
}
