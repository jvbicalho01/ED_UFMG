#include <iostream>
#include <sstream>
#include <string>

class No {
 public:
  No();

 private:
  int _chave;
  No* _esq;
  No* _dir;

  friend class ArvoreBinaria;
};

No::No() {
  _esq = nullptr;
  _dir = nullptr;
}

class Fila {
 public:
  Fila() { _tamanho = 0; };
  int GetTamanho() { return _tamanho; };
  bool Vazia() { return _tamanho == 0; };

 protected:
  int _tamanho;
};

class FilaArranjo : public Fila {
 public:
  FilaArranjo();
  void Enfileira(No* item);
  No* Desenfileira();
  void Limpa();

 private:
  int _frente;
  int _tras;
  static const int MAXTAM = 500;
  No* _itens[MAXTAM];
};

FilaArranjo::FilaArranjo() : Fila() {
  _frente = 0;
  _tras = 0;
}

void FilaArranjo::Enfileira(No* item) {
  if (_tamanho == MAXTAM)
    throw "Fila Cheia!";
  _itens[_tras] = item;
  // fila circular
  _tras = (_tras + 1) % MAXTAM;
  _tamanho++;
}

No* FilaArranjo::Desenfileira() {
  No* aux;
  if (_tamanho == 0)
    throw "Fila está vazia!";
  aux = _itens[_frente];
  // fila circular
  _frente = (_frente + 1) % MAXTAM;
  _tamanho--;
  return aux;
}

void FilaArranjo::Limpa() {
  _frente = 0;
  _tras = 0;
  _tamanho = 0;
}

class ArvoreBinaria {
 public:
  ArvoreBinaria();
  ~ArvoreBinaria();

  void Insere(int chave);
  // void Caminha()
  void Limpa();
  void CaminhaPorNivel(std::string* saida);

 private:
  void InsereRecursivo(No*& p, int chave);
  void ApagaRecursivo(No* p);

  // void PreOrdem(No* p);
  // void InOrdem(No* p);
  // void PosOrdem(No* p);

  No* _raiz;
};

ArvoreBinaria::ArvoreBinaria() {
  _raiz = nullptr;
}

void ArvoreBinaria::InsereRecursivo(No*& p, int chave) {
  if (p == nullptr) {
    p = new No();
    p->_chave = chave;
  } else {
    if (chave < p->_chave) {
      InsereRecursivo(p->_esq, chave);
    } else {
      InsereRecursivo(p->_dir, chave);
    }
  }
}

void ArvoreBinaria::Insere(int chave) {
  InsereRecursivo(_raiz, chave);
}

void ArvoreBinaria::ApagaRecursivo(No* p) {
  if (p != nullptr) {
    ApagaRecursivo(p->_esq);
    ApagaRecursivo(p->_dir);
    delete p;
  }
}

void ArvoreBinaria::CaminhaPorNivel(std::string* saida) {
  FilaArranjo F;
  No* p;

  F.Enfileira(_raiz);
  while (!F.Vazia()) {
    p = F.Desenfileira();
    if (p != nullptr) {
      // std::cout << p->_chave << " ";
      *saida += std::to_string(p->_chave);
      *saida += " ";

      // ss << p->_chave << " ";

      F.Enfileira(p->_esq);
      F.Enfileira(p->_dir);
    }
  }
}

void ArvoreBinaria::Limpa() {
  ApagaRecursivo(_raiz);
  _raiz = nullptr;
}

ArvoreBinaria::~ArvoreBinaria() {
  Limpa();
}

int main() {
  ArvoreBinaria arvore;
  int casos = 0;
  int tam = 0;
  int valor = 0;
  std::string output;
  int tam_output = 0;
  std::stringstream ss;

  std::cin >> casos;

  for (int i = 0; i < casos; i++) {
    std::cin >> tam;

    for (int j = 0; j < tam; j++) {
      std::cin >> valor;
      arvore.Insere(valor);
    }

    // std::cout << "Case " << i + 1 << ":" << std::endl;

    output += "Case ";
    output += std::to_string(i + 1);
    output += ":";
    output += "\n";
    arvore.CaminhaPorNivel(&output);
    tam_output = output.size();
    output.resize(tam_output - 1);

    output += "\n\n";

    arvore.Limpa();
  }

  std::cout << output;

  return 0;
}