#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <string>

using namespace std;

void escreveArquivo(FILE* arquivo) {
  // int numero = 6;
  fprintf(arquivo, "funcionou!!");
}

int main() {
  /*
  // string nome;
  char nome[100] = "";


  printf("Digite uma palavra: ");

  // scanf("%[^0-9]", nome);

  char carta[3];
  int numero;
  char naipe;

  // string copy_nome = nome;

  // cout << nome << endl;
  // cout << copy_nome << endl;

  // cout << "tamanho nome: " << copy_nome.length() << endl;

  scanf("%s", carta);

  numero = carta[0] - '0';
  naipe = carta[1];

  cout << numero << " " << naipe << endl;

  // cout << carta << endl;

  // cout << nome[0] << " " << nome[1] << " " << nome[2] << " " << nome[3] << "
  // "
  // << nome[4] << endl;

    for (int i = 0; i < 3; i++) {
      if (carta[i] == '\0') {
        cout << "achei"
             << " " << i << endl;
      }
    }

  std::string nome = "Joao Vitor ";
  int tam_nome = nome.size();

  std::cout << nome << tam_nome << std::endl;

  nome.resize(tam_nome - 1);
  tam_nome = nome.size();

  std::cout << nome << tam_nome << std::endl;


  std::string nome = "Joao Vitor";

  char* nome_char;

  nome_char = &nome[0];

  FILE* teste;
  teste = fopen("teste.txt", "wt");

  fprintf(teste, "%s", nome_char);

  // escreveArquivo(teste);

  fclose(teste);
  */

   return 0;
}