#include <iostream>
#include <sstream>

using namespace std;

void printArray(string* arr, int n);
void printPalavras(string* arr, int n, stringstream& saida);
string buscaPalavra(string* arr, string palavra, int n);
bool temPalavra(string* arr, string palavra, int n);

int main() {
  string palavras[80];
  string s_num_textos, palavra_alvo, aux, aux2;
  int num_textos = 0;
  int j = 0, pos = -1;

  stringstream saida;

  // Pegando a quantidade de textos a serem lidos
  getline(cin, s_num_textos);
  num_textos = stoi(s_num_textos);

  // Loop para ler os textos
  for (int i = 0; i < num_textos; i++) {
    // Lendo os textos
    getline(cin, aux2);

    // Lendo palavra a ser buscada
    getline(cin, palavra_alvo);
    stringstream ss(aux2);
    j = 0;

    // Lendo cada palavra e armazenando no vetor
    while (getline(ss, aux, ' ')) {
      palavras[j] = aux;
      j++;
    }

    // printPalavras(palavras, j, saida);

    saida << buscaPalavra(palavras, palavra_alvo, j) << endl;
  }

  cout << saida.str();
}

bool temPalavra(string* arr, string palavra, int n) {
  for (int i = 0; i < n; i++) {
    if (arr[i] == palavra)
      return true;
  }

  return false;
}

string buscaPalavra(string* arr, string palavra, int n) {
  int pos = 0;
  string posicoes;
  for (int i = 0; i < n; i++) {
    if (arr[i] == palavra) {
      posicoes += to_string(pos);
      posicoes += " ";
    }

    pos += arr[i].size() + 1;
  }

  if (!temPalavra(arr, palavra, n))
    return "-1";

  if (posicoes.size() > 0)
    posicoes.pop_back();

  return posicoes;
}

void printArray(string* arr, int n) {
  for (int i = 0; i < n; i++) {
    cout << arr[i] << endl;
  }
}

void printPalavras(string* palavras, int n, stringstream& saida) {
  for (int i = 0; i < n; i++) {
    if (i == n - 1) {
      saida << palavras[i];
      continue;
    }

    saida << palavras[i] << " ";
  }

  saida << endl;
}