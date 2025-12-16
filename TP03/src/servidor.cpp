#include <getopt.h>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>

using std::cout;
using std::endl;
using std::ifstream;
using std::istringstream;
using std::ofstream;
using std::stringstream;

#include "hash.hpp"

char input_name[100];
char output_name[100];

void parseArgs(int argc, char** argv) {
  extern char* optarg;

  int opcao;

  input_name[0] = 0;
  output_name[0] = 0;

  while ((opcao = getopt(argc, argv, "i:I:o:O:")) != EOF) {
    switch (opcao) {
      case 'i':
      case 'I':
        strcpy(input_name, optarg);
        break;

      case 'o':
      case 'O':
        strcpy(output_name, optarg);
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

void processaArquivo(ifstream& arq_input, ofstream& arq_output) {
  // arq_output << "ola, tudo bem?!" << endl;
  int aux;
  arq_input >> aux;

  Hash tabela_hash(aux);

  int destinatario;
  int email_id;
  int num_palavras;
  string mensagem;
  string operacao;

  Email email_aux;

  string str_aux;
  string msg_aux;

  string linhas;

  while (getline(arq_input, linhas)) {
    if (linhas == "") {
      getline(arq_input, linhas);
    }

    stringstream linha_atual(linhas);

    linha_atual >> operacao;

    if (operacao == "ENTREGA") {
      linha_atual >> destinatario >> email_id >> num_palavras;

      mensagem = "";

      for (int i = 0; i < num_palavras; i++) {
        linha_atual >> str_aux;
        mensagem.append(str_aux);
        if (i < num_palavras - 1) {
          mensagem.append(" ");
        }
      }

      tabela_hash.insere(Email(destinatario, email_id, num_palavras, mensagem));
      arq_output << "OK: MENSAGEM " << email_id << " PARA " << destinatario
                 << " ARMAZENADA EM " << tabela_hash.funcaoHash(destinatario)
                 << endl;

    }

    else if (operacao == "CONSULTA") {
      linha_atual >> destinatario >> email_id;

      email_aux = tabela_hash.consulta(Email(destinatario, email_id));

      arq_output << "CONSULTA " << email_aux.getDestinatario() << " "
                 << email_aux.getEmailID() << ": " << email_aux.getMensagem()
                 << endl;
    } else if (operacao == "APAGA") {
      linha_atual >> destinatario >> email_id;

      if (tabela_hash.temElemento(Email(destinatario, email_id))) {
        tabela_hash.remove(Email(destinatario, email_id));
        arq_output << "OK: MENSAGEM APAGADA" << endl;
      } else {
        arq_output << "ERRO: MENSAGEM INEXISTENTE" << endl;
      }
    } else {
      erroAssert(false,
                 "Nao foi encontrado um comando valido. Apenas os comandos "
                 "ENTREGA, CONSULTA e APAGA sao validos!");
    }
  }
}

int main(int argc, char** argv) {
  parseArgs(argc, argv);

  ifstream arq_input;
  ofstream arq_output;

  // abre os arquivos de entrada e saida
  arq_input.open(input_name);
  erroAssert(!arq_input.fail(), "Erro na abertura do arquivo de entrada!");
  arq_output.open(output_name);
  erroAssert(!arq_output.fail(), "Erro na abertura do arquivo de saida!");

  processaArquivo(arq_input, arq_output);

  // fecha os arquivos
  arq_input.close();
  arq_output.close();
}