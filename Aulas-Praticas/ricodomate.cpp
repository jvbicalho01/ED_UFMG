#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

int main() {
  int tamanho = 0;
  float vol_termica = 0;
  float vol_cuia = 0;
  std::string pessoas[10];
  std::string rico;

  std::cin >> tamanho >> vol_termica >> vol_cuia;

  for (int i = 0; i < tamanho; i++) {
    std::cin >> pessoas[i];
  }

  rico = pessoas[0];

  int i = 0;

  while (vol_termica > vol_cuia) {
    vol_termica = vol_termica - vol_cuia;
    i++;
    rico = pessoas[i % tamanho];
  }

  std::cout << rico << " " << std::fixed << std::setprecision(1) << vol_termica
            << std::endl;

  return 0;
}