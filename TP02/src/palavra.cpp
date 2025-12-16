#include "palavra.hpp"

// variavel global para auxiliar na ordenacao das palaras
string alfabeto = "abcdefghijklmnopqrstuvwxyz";

Palavra::Palavra(string palavra) {
  _palavra_str = palavra;
  _repeticoes = 1;
}

void Palavra::setPalavra(string palavra) {
  _palavra_str = palavra;
}

void Palavra::setQuantidade(int repeticoes) {
  _repeticoes = repeticoes;
}

string Palavra::getPalavra() {
  return _palavra_str;
}

int Palavra::getRepeticoes() {
  return _repeticoes;
}

string Palavra::getPalavraOrdenada() {
  return _palavra_ordenada;
}

void Palavra::ordenaPalavra(string ordem) {
  int tam = _palavra_str.length();
  _palavra_ordenada = _palavra_str;

  // a cada palavra do texto utiliza a string global alfabeto para,
  // em cada letra colocar na variavel auxiliar a letra
  // correspondente na ordem lexicografica passada
  for (int i = 0; i < tam; i++) {
    if (_palavra_ordenada[i] >= 97 && _palavra_ordenada[i] <= 122) {
      _palavra_ordenada[i] = alfabeto[ordem.find(_palavra_ordenada[i])];
    }
  }
}

void Palavra::incrementa() {
  _repeticoes++;
}

void Palavra::printPalavra() {
  cout << _palavra_str << " " << _repeticoes << endl;
}

Palavra& Palavra::operator=(const Palavra& nova_palavra) {
  _palavra_str = nova_palavra._palavra_str;
  _repeticoes = nova_palavra._repeticoes;
  _palavra_ordenada = nova_palavra._palavra_ordenada;
  return *this;
}

bool Palavra::operator==(const Palavra& outra_palavra) {
  if (_palavra_str == outra_palavra._palavra_str) {
    return true;
  } else {
    return false;
  }
}

bool Palavra::operator!=(const Palavra& outra_palavra) {
  if (_palavra_str != outra_palavra._palavra_str) {
    return true;
  } else {
    return false;
  }
}

bool Palavra::operator<(const Palavra& outra_palavra) {
  if (_palavra_ordenada.compare(outra_palavra._palavra_ordenada) < 0) {
    return true;
  } else {
    return false;
  }
}

bool Palavra::operator>(const Palavra& outra_palavra) {
  if (_palavra_ordenada.compare(outra_palavra._palavra_ordenada) > 0) {
    return true;
  } else {
    return false;
  }
}

bool Palavra::operator<=(const Palavra& outra_palavra) {
  return (*this == outra_palavra || *this < outra_palavra);
}

bool Palavra::operator>=(const Palavra& outra_palavra) {
  return (*this == outra_palavra || *this > outra_palavra);
}