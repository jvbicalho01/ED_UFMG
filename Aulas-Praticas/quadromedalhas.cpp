#include <iostream>
#include <string>

using namespace std;

class Pais {
 public:
  Pais() : _nome(""), _med_ouro(0), _med_prata(0), _med_bronze(0){};

  Pais(string nome, int med_ouro, int med_prata, int med_bronze);

  Pais& operator=(const Pais& outro_pais);

  void setNome(string nome);
  void setOuro(int med_ouro);
  void setPrata(int med_prata);
  void setBronze(int med_bronze);

  string getNome();
  int getOuro();
  int getPrata();
  int getBronze();

 private:
  string _nome;
  int _med_ouro;
  int _med_prata;
  int _med_bronze;
};

Pais::Pais(string nome, int med_ouro, int med_prata, int med_bronze) {
  _nome = nome;
  _med_ouro = med_ouro;
  _med_prata = med_prata;
  _med_bronze = med_bronze;
}

void Pais::setNome(string nome) {
  _nome = nome;
}

void Pais::setOuro(int med_ouro) {
  _med_ouro = med_ouro;
}

void Pais::setPrata(int med_prata) {
  _med_prata = med_prata;
}

void Pais::setBronze(int med_bronze) {
  _med_bronze = med_bronze;
}

string Pais::getNome() {
  return _nome;
}

int Pais::getOuro() {
  return _med_ouro;
}

int Pais::getPrata() {
  return _med_prata;
}

int Pais::getBronze() {
  return _med_bronze;
}

Pais& Pais::operator=(const Pais& outro_pais) {
  if (this == &outro_pais) {
    return *this;
  }

  _nome = outro_pais._nome;
  _med_ouro = outro_pais._med_ouro;
  _med_prata = outro_pais._med_prata;
  _med_bronze = outro_pais._med_bronze;

  return *this;
}

void preencheQuadro(Pais* paises, int num_paises) {
  string nome;
  int med_ouro;
  int med_prata;
  int med_bronze;

  for (int i = 0; i < num_paises; i++) {
    cin >> nome >> med_ouro >> med_prata >> med_bronze;

    paises[i].setNome(nome);
    paises[i].setOuro(med_ouro);
    paises[i].setPrata(med_prata);
    paises[i].setBronze(med_bronze);
  }
}

void printQuadro(Pais* paises, int num_paises) {
  for (int i = 0; i < num_paises; i++) {
    cout << paises[i].getNome() << " " << paises[i].getOuro() << " "
         << paises[i].getPrata() << " " << paises[i].getBronze() << endl;
  }
}

void ordenaQuadro(Pais* paises, int num_paises) {
  Pais aux;
  for (int i = 0; i < num_paises; i++) {
    for (int j = 1; j < num_paises - i; j++) {
      if (paises[j - 1].getOuro() < paises[j].getOuro()) {
        aux = paises[j - 1];
        paises[j - 1] = paises[j];
        paises[j] = aux;
      } else if (paises[j - 1].getOuro() == paises[j].getOuro()) {
        if (paises[j - 1].getPrata() < paises[j].getPrata()) {
          aux = paises[j - 1];
          paises[j - 1] = paises[j];
          paises[j] = aux;
        } else if (paises[j - 1].getPrata() == paises[j].getPrata()) {
          if (paises[j - 1].getBronze() < paises[j].getBronze()) {
            aux = paises[j - 1];
            paises[j - 1] = paises[j];
            paises[j] = aux;
          } else if (paises[j - 1].getBronze() == paises[j].getBronze()) {
            if (paises[j - 1].getNome().compare(paises[j].getNome()) > 0) {
              aux = paises[j - 1];
              paises[j - 1] = paises[j];
              paises[j] = aux;
            }
          }
        }
      }
    }
  }
}

int main() {
  Pais* paises;
  int num_paises;

  cin >> num_paises;

  paises = new Pais[num_paises];

  preencheQuadro(paises, num_paises);
  // printQuadro(paises, num_paises);
  ordenaQuadro(paises, num_paises);
  printQuadro(paises, num_paises);

  return 0;
}