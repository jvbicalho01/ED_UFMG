#ifndef PALAVRA_HPP
#define PALAVRA_HPP

#define TAM_ALFABETO 26

#include "memlog.hpp"
#include "msgassert.hpp"

#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;

class Palavra {
 private:
  string _palavra_str;
  int _repeticoes;
  // string _ordem_lex;
  string _palavra_ordenada;

 public:
  Palavra() : _palavra_str(""), _repeticoes(0){};
  Palavra(string palavra);

  void setPalavra(string palavra);
  void setQuantidade(int repeticoes);

  string getPalavra();
  int getRepeticoes();
  string getPalavraOrdenada();

  void ordenaPalavra(string ordem);

  void incrementa();
  void printPalavra();

  Palavra& operator=(const Palavra& outra_palavra);

  bool operator==(const Palavra& outra_palavra);
  bool operator!=(const Palavra& outra_palavra);
  bool operator<(const Palavra& outra_palavra);
  bool operator>(const Palavra& outra_palavra);
  bool operator<=(const Palavra& outra_palavra);
  bool operator>=(const Palavra& outra_palavra);
};

#endif