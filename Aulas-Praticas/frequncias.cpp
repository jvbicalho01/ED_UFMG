// forms.gle/UHEMGdUsNS8qftyn8

#include <iostream>
using namespace std;

void Bolha(int* v, int n);
void printFrequencia(int* array, bool* repetido, int n);
void inicializaRepetido(bool* r, int n);

int main() {
  // int array[2000];
  // bool repetido[2000];
  int tam = 0;

  cin >> tam;
  int* array = new int[tam];
  bool* repetido = new bool[tam];
  inicializaRepetido(repetido, tam);

  for (int i = 0; i < tam; i++) {
    cin >> array[i];
  }

  Bolha(array, tam);

  printFrequencia(array, repetido, tam);
  free(array);
  free(repetido);
}

void Bolha(int* v, int n) {
  int i, j, aux;
  for (i = 0; i < n - 1; i++)
    for (j = 1; j < n - i; j++)
      if (v[j] < v[j - 1]) {
        aux = v[j - 1];
        v[j - 1] = v[j];
        v[j] = aux;
      }
}

void inicializaRepetido(bool* r, int n) {
  for (int i = 0; i < n; i++) {
    r[i] = false;
  }
}

void printFrequencia(int* array, bool* repetido, int n) {
  for (int i = 0; i < n; i++) {
    if (repetido[i])
      continue;

    int qtd = 1;
    for (int j = i + 1; j < n; j++) {
      if (array[i] == array[j]) {
        qtd++;
        repetido[j] = true;
      }
    }

    cout << array[i] << " aparece " << qtd << " vez(es)" << endl;
  }
}