#include <getopt.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mat.h"
#include "memlog.h"
#include "msgassert.h"

// definicoes de operacoes a serem testadas
#define OPSOMAR 1
#define OPMULTIPLICAR 2
#define OPTRANSPOR 3
#define OPCRIAR 4

// variaveis globais para opcoes
static int opescolhida;
int leitura_1, leitura_2;
char lognome[100];
char outnome[100];
int optx, opty, regmem;
char matriz_1[100];
char matriz_2[100];
char resultado[100];

void uso()
// Descricao: imprime as opcoes de uso
// Entrada: nao tem
// Saida: impressao das opcoes de linha de comando
{
  fprintf(stderr, "matop\n");
  fprintf(stderr, "\t-s \t(somar matrizes) \n");
  fprintf(stderr, "\t-m \t(multiplicar matrizes) \n");
  fprintf(stderr, "\t-t \t(transpor matriz)\n");
  fprintf(stderr, "\t-1 <arq> \t(arquivo de entrada para a matriz 1)\n");
  fprintf(stderr, "\t-2 <arq> \t(arquivo de entrada para a matriz 2)\n");
  fprintf(
      stderr,
      "\t-o <arq> \t(cria o arquivo que ira salvar o resultado da operacao)\n");
  fprintf(stderr, "\t-c <arq> \t(cria matriz e salva em arq)\n");
  fprintf(stderr, "\t-p <arq>\t(arquivo de registro de acesso)\n");
  fprintf(stderr, "\t-l \t(registrar acessos a memoria)\n");
  fprintf(stderr, "\t-x <int>\t(primeira dimensao)\n");
  fprintf(stderr, "\t-y <int>\t(segunda dimensao)\n");
}

void parse_args(int argc, char** argv)
// Descricao: le as opcoes da linha de comando e inicializa variaveis
// Entrada: argc e argv
// Saida: optescolhida, optx, opty, regmem, lognome
{
  // variaveis externas do getopt
  extern char* optarg;
  extern int optind;

  // variavel auxiliar
  int c;

  // inicializacao variaveis globais para opcoes
  opescolhida = -1;
  leitura_1 = -1;
  leitura_2 = -1;
  optx = -1;
  opty = -1;
  regmem = 0;
  lognome[0] = 0;
  outnome[0] = 0;
  matriz_1[0] = 0;
  matriz_2[0] = 0;
  resultado[0] = 0;

  // getopt - letra indica a opcao, : junto a letra indica parametro
  // no caso de escolher mais de uma operacao, vale a ultima
  // while ((c = getopt(argc, argv, "smtp:x:y:1:2:lh")) != EOF)
  while ((c = getopt(argc, argv, "smtc:p:x:y:1:2:o:lh")) != EOF)
    switch (c) {
      case 'm':
        avisoAssert(opescolhida == -1, "Mais de uma operacao escolhida");
        opescolhida = OPMULTIPLICAR;
        break;
      case 's':
        avisoAssert(opescolhida == -1, "Mais de uma operacao escolhida");
        opescolhida = OPSOMAR;
        break;
      case 't':
        avisoAssert(opescolhida == -1, "Mais de uma operacao escolhida");
        opescolhida = OPTRANSPOR;
        break;
      case 'c':
        avisoAssert(opescolhida == -1, "Mais de uma operacao escolhida");
        opescolhida = OPCRIAR;
        strcpy(outnome, optarg);
        break;
      case 'p':
        strcpy(lognome, optarg);
        break;
      case 'x':
        optx = atoi(optarg);
        break;
      case 'y':
        opty = atoi(optarg);
        break;
      case '1':
        strcpy(matriz_1, optarg);
        leitura_1 = 1;
        break;
      case '2':
        strcpy(matriz_2, optarg);
        leitura_2 = 1;
        break;
      case 'l':
        regmem = 1;
        break;
      case 'o':
        strcpy(resultado, optarg);
        break;
      case 'h':
      default:
        uso();
        exit(1);
    }
  // verificacao da consistencia das opcoes
  erroAssert(opescolhida > 0, "matop - necessario escolher operacao");
  erroAssert(
      strlen(lognome) > 0,
      "matop - nome de arquivo de registro de acesso tem que ser definido");

  if (leitura_1 == 1) {
    erroAssert(strlen(matriz_1) > 0,
               "matop - nome de arquivo de saida tem que ser definido");
    erroAssert(strlen(resultado) > 0,
               "matop - nome de arquivo de saida tem que ser definido");
  }
  if (leitura_2 == 1) {
    erroAssert(strlen(matriz_2) > 0,
               "matop - nome de arquivo de saida tem que ser definido");
    erroAssert(strlen(resultado) > 0,
               "matop - nome de arquivo de saida tem que ser definido");
  }
  if (opescolhida == OPCRIAR) {
    erroAssert(strlen(outnome) > 0,
               "matop - nome de arquivo de saida tem que ser definido");
    erroAssert(optx > 0, "matop - dimensao X da matriz tem que ser positiva");
    erroAssert(opty > 0, "matop - dimensao Y da matriz tem que ser positiva");
  }
}

int main(int argc, char** argv)
// Descricao: programa principal para execucao de operacoes de matrizes
// Entrada: argc e argv
// Saida: depende da operacao escolhida
{
  // ate 3 matrizes sao utilizadas, dependendo da operacao
  mat_tipo a, b, c;
  FILE* outfile;
  FILE* input_1;
  FILE* input_2;
  FILE* result;

  // avaliar linha de comando
  parse_args(argc, argv);

  // iniciar registro de acesso
  iniciaMemLog(lognome);

  // ativar ou nao o registro de acesso
  if (regmem) {
    ativaMemLog();
  } else {
    desativaMemLog();
  }

  // execucao dependente da operacao escolhida
  switch (opescolhida) {
    case OPSOMAR:
      // cria matrizes a e b aleatorias, que sao somadas para a matriz c
      // matriz c é impressa e salva em um arquivo, alem de todas as matrizes
      // serem destruidas
      input_1 = fopen(matriz_1, "rt");
      input_2 = fopen(matriz_2, "rt");
      result = fopen(resultado, "wt");
      defineFaseMemLog(0);
      // criaMatriz(&a, optx, opty, 0);
      //  inicializaMatriz(&a);
      leMatriz(&a, input_1, 0);
      // criaMatriz(&b, optx, opty, 1);
      //  inicializaMatriz(&b);
      leMatriz(&b, input_2, 1);
      criaMatriz(&c, a._rows, a._columns, 2);
      inicializaMatrizNula(&c);
      defineFaseMemLog(1);
      acessaMatriz(&a);
      acessaMatriz(&b);
      acessaMatriz(&c);
      somaMatrizes(&a, &b, &c);
      defineFaseMemLog(2);
      acessaMatriz(&c);
      salvaResultado(&c, result);
      if (regmem)
        imprimeMatriz(&c);
      destroiMatriz(&a);
      destroiMatriz(&b);
      destroiMatriz(&c);
      fclose(input_1);
      fclose(input_2);
      fclose(result);
      break;
    case OPMULTIPLICAR:
      // cria matrizes a e b aleatorias, que sao multiplicadas para matriz c
      // matriz c é impressa e salva em um arquivo, alem de todas as matrizes
      // serem destruidas
      input_1 = fopen(matriz_1, "rt");
      input_2 = fopen(matriz_2, "rt");
      result = fopen(resultado, "wt");
      defineFaseMemLog(0);
      // criaMatriz(&a, optx, opty, 0);
      //  inicializaMatriz(&a);
      leMatriz(&a, input_1, 0);
      // criaMatriz(&b, opty, optx, 1);
      //  inicializaMatriz(&b);
      leMatriz(&b, input_2, 1);
      criaMatriz(&c, a._rows, b._columns, 2);
      inicializaMatrizNula(&c);
      defineFaseMemLog(1);
      acessaMatriz(&a);
      acessaMatriz(&b);
      acessaMatriz(&c);
      multiplicaMatrizes(&a, &b, &c);
      defineFaseMemLog(2);
      acessaMatriz(&c);
      salvaResultado(&c, result);
      if (regmem)
        imprimeMatriz(&c);
      destroiMatriz(&a);
      destroiMatriz(&b);
      destroiMatriz(&c);
      fclose(input_1);
      fclose(input_2);
      fclose(result);
      break;
    case OPTRANSPOR:
      // cria matriz a aleatoria, que e transposta, impressa, salva e destruida
      input_1 = fopen(matriz_1, "rt");
      result = fopen(resultado, "wt");
      defineFaseMemLog(0);
      // criaMatriz(&a, optx, opty, 0);
      //  inicializaMatriz(&a);
      leMatriz(&a, input_1, 0);
      defineFaseMemLog(1);
      acessaMatriz(&a);
      transpoeMatriz(&a);
      defineFaseMemLog(2);
      acessaMatriz(&a);
      salvaResultado(&a, result);
      if (regmem)
        imprimeMatriz(&a);
      destroiMatriz(&a);
      fclose(input_1);
      fclose(result);
      break;
    case OPCRIAR:
      // cria matriz a aleatoria, que e salva
      outfile = fopen(outnome, "wt");
      erroAssert(outfile != NULL, "Erro na criacao do arquivo de saida");
      defineFaseMemLog(0);
      criaMatriz(&a, optx, opty, 0);
      inicializaMatriz(&a);
      defineFaseMemLog(1);
      defineFaseMemLog(2);
      acessaMatriz(&a);
      salvaMatriz(&a, outfile);
      destroiMatriz(&a);
      fclose(outfile);
      break;
    default:
      // nao deve ser executado, pois ha um erroAssert em parse_args
      uso();
      exit(1);
  }

  // conclui registro de acesso
  return finalizaMemLog();
}
