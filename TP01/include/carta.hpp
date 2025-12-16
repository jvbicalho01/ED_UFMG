#ifndef CARTA
#define CARTA

#define NUM_CARTAS 5

#include "memlog.hpp"
#include "msgassert.hpp"

#include <iostream>
#include <string>

using std::string;

class Carta {
 public:
  Carta() : _naipe('Z'), _numero(0){};  // constructor padrao
  Carta(char naipe, int numero);
  void setNaipe(char naipe);
  void setNumero(int numero);

  char getNaipe();
  int getNumero();

 private:
  char _naipe;
  int _numero;

  friend class Jogador;
  friend class Partida;
};

#endif