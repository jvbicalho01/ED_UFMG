#include "carta.hpp"

// constructor para a carta
Carta::Carta(char naipe, int numero) {
  _naipe = naipe;
  _numero = numero;
}

// define o naipe da carta
void Carta::setNaipe(char naipe) {
  _naipe = naipe;
}

// define o numero da carta
void Carta::setNumero(int numero) {
  _numero = numero;
}

// retorna o naipe da carta
char Carta::getNaipe() {
  return _naipe;
}

// retorna o numero da carta
int Carta::getNumero() {
  return _numero;
}