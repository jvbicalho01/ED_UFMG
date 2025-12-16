#include "memlog.hpp"
#include "msgassert.hpp"
#include "palavra.hpp"
#include "texto.hpp"

#include <getopt.h>
#include <cstring>
#include <fstream>
#include <sstream>

using std::cout;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::stringstream;

// variaveis globais
char input_name[100];
char output_name[100];
int tam_particao;
int mediana;

void parseArgs(int argc, char** argv) {
  extern char* optarg;

  int opcao;

  input_name[0] = 0;
  output_name[0] = 0;
  mediana = -1;
  tam_particao = -1;

  while ((opcao = getopt(argc, argv, "i:I:o:O:m:M:s:S:n:")) != EOF) {
    switch (opcao) {
      case 'i':
      case 'I':
        strcpy(input_name, optarg);
        break;

      case 'o':
      case 'O':
        strcpy(output_name, optarg);
        break;

      case 'm':
      case 'M':
        mediana = atoi(optarg);
        break;

      case 's':
      case 'S':
        tam_particao = atoi(optarg);
        break;
    }
    // erroAssert(strlen(input_name) > 0,
    //"nome de arquivo de entrada tem que ser definido");

    // erroAssert(strlen(output_name) > 0,
    //"nome de arquivo de saida tem que ser definido");

    // erroAssert(mediana > 0, "Tamanho da mediana deve ser
    // positivo"); erroAssert(tam_particao > 0, "Tamanho da particao
    // deve ser positivo");
  }
}

int main(int argc, char** argv) {
  // parseArgs(argc, argv, input_name, output_name, pivo, mediana,
  // num_palavras);
  parseArgs(argc, argv);

  ifstream arq_input;
  ofstream arq_output;

  // abre os arquivos de entrada e saida
  arq_input.open(input_name);
  erroAssert(!arq_input.fail(), "Erro na abertura do arquivo de entrada!");
  arq_output.open(output_name);
  erroAssert(!arq_output.fail(), "Erro na abertura do arquivo de saida!");

  Texto text;

  // chama a funcao responsavel pela leitura de todo o arquivo
  text.processaArquivo(arq_input, arq_output);

  // fecha os arquivos
  arq_input.close();
  arq_output.close();

  return 0;
}