#ifndef TEXTO_HPP
#define TXTO_HPP

#include "palavra.hpp"

#include <cstring>
#include <fstream>
#include <sstream>

using std::cout;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::stringstream;

class Texto {
 private:
  Palavra* _lista_palavras;
  string _ordem_lex;
  int _num_palavras;
  int _num_palavras_unicas;

 public:
  Texto()
      : _lista_palavras(nullptr),
        _ordem_lex(""),
        _num_palavras(0),
        _num_palavras_unicas(0){};
  // Texto(string palavra);

  void setOrdemLex(string ordem);
  void setNumPalavras(int num_palavras);

  void addPalavra(string palavra);
  bool procuraPalavra(string palavra);

  void ordenaPalavras(string ordem);

  void BubbleSort(Palavra* palavras, int n);

  void insertionSort(Palavra* palavras, int esq, int dir, int n);

  void Particao(int esq, int dir, int* i, int* j, Palavra* palavras);

  void Ordena(int esq, int dir, Palavra* palavras);

  void quickSort(Palavra* palavras, int n);

  void incrementaPalavra(string palavra);

  void processaArquivo(ifstream& arq_input, ofstream& arq_output);

  void processaTexto(ifstream& arq_input, string* ordem_entrada);

  void processaOrdem(ifstream& arq_input, string* ordem_entrada);

  void printOutput(ofstream& output);
};

#endif