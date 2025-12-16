#include <iostream>
#include <string>

class Celula {
 public:
  Celula();

 private:
  char c;
  Celula* prox;

  friend class PilhaEncadeada;
};

Celula::Celula() {
  prox = nullptr;
}

class Pilha {
 public:
  Pilha() { tamanho = 0; };
  int GetTamanho() { return tamanho; };
  bool Vazia() { return tamanho == 0; };

  virtual void Empilha(char c) = 0;
  virtual char Desempilha() = 0;
  virtual void Limpa() = 0;

 protected:
  int tamanho;
};

class PilhaEncadeada : public Pilha {
 public:
  PilhaEncadeada();
  virtual ~PilhaEncadeada();

  void Empilha(char c);
  char Desempilha();
  void Limpa();

 protected:
  Celula* topo;
};

PilhaEncadeada::PilhaEncadeada() : Pilha() {
  topo = nullptr;
}

void PilhaEncadeada::Empilha(char c) {
  Celula* nova;

  nova = new Celula();
  nova->c = c;
  nova->prox = topo;
  topo = nova;
  tamanho++;
}

char PilhaEncadeada::Desempilha() {
  char aux;
  Celula* p;

  if (tamanho == 0) {
    std::cout << "Pilha vazia!" << std::endl;
  }

  aux = topo->c;
  p = topo;
  topo = topo->prox;
  delete p;
  tamanho--;

  return aux;
}

void PilhaEncadeada::Limpa() {
  while (!Vazia()) {
    Desempilha();
  }
}

PilhaEncadeada::~PilhaEncadeada() {
  Limpa();
}

int main() {
  std::string s;
  std::cin >> s;

  PilhaEncadeada pilha;

  for (int i = 0; i < s.size(); i++) {
    if (s[i] == '(') {
      pilha.Empilha(s[i]);
    } else if (pilha.GetTamanho() > 0 && s[i] == ')') {
      pilha.Desempilha();
    }
  }

  if (pilha.GetTamanho() == 0) {
    std::cout << "Partiu RU!" << std::endl;
  } else {
    std::cout << "Ainda temos " << pilha.GetTamanho()
              << " assuntos(s) pendente(s)!" << std::endl;
  }

  return 0;
}
