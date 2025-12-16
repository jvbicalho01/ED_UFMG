// forms.gle/uvZDD2juj1DG2cZ28

#include <iostream>
#include <sstream>

using namespace std;

void printArray(std::string* arr, int n);
void printTokens(std::string* arr, int n, stringstream& saida);
void insertionSort(string* arr, int n);

int main() {
  string tokens[50];
  string aux;
  string aux2;
  string snum_strings;
  int num_strings = 0;
  int j = 0;

  stringstream saida;

  getline(cin, snum_strings);
  num_strings = stoi(snum_strings);

  string* strings = new string[num_strings];

  for (int i = 0; i < num_strings; i++) {
    getline(cin, aux2);
    strings[i] = aux2;

    stringstream ss(strings[i]);
    j = 0;
    while (getline(ss, aux, ' ')) {
      tokens[j] = aux;
      j++;
    }

    insertionSort(tokens, j);
    printTokens(tokens, j, saida);
  }

  cout << saida.str();
}

void printArray(std::string* arr, int n) {
  for (int i = 0; i < n; i++) {
    cout << arr[i] << endl;
  }
}

void printTokens(string* tokens, int n, stringstream& saida) {
  for (int i = 0; i < n; i++) {
    if (i == n - 1) {
      saida << tokens[i];
      continue;
    }

    saida << tokens[i] << " ";
  }
  saida << endl;
}

void insertionSort(string* arr, int n) {
  int i, j;
  string key;

  for (i = 1; i < n; i++) {
    key = arr[i];
    j = i - 1;

    while (j >= 0 && arr[j].length() < key.length()) {
      arr[j + 1] = arr[j];
      j = j - 1;
    }
    arr[j + 1] = key;
  }
}