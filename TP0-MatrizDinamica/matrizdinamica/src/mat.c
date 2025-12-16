#include "mat.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "memlog.h"
#include "msgassert.h"

// limite superior da inicializacao aleatoria
#define INITRANDOMRANGE 100
// Macro que realiza swap sem variavel auxiliar
#define ELEMSWAP(x, y) (x += y, y = x - y, x -= y)

void criaMatriz(mat_tipo* mat, int tx, int ty, int id)
// Descricao: cria matriz com dimensoes tx X ty
// Entrada: mat, tx, ty, id
// Saida: mat
{
  // verifica se os valores de tx e ty são validos
  erroAssert(tx > 0, "Dimensao nula");
  erroAssert(ty > 0, "Dimensao nula");

  // inicializa as dimensoes da matriz
  mat->_rows = tx;
  mat->_columns = ty;

  mat->_m = NULL;

  // aloca memoria para o vetor de linhas
  mat->_m = (double**)malloc(mat->_rows * sizeof(double*));

  // alocando memoria para as colunas de cada linha
  for (int i = 0; i < mat->_rows; i++) {
    mat->_m[i] = (double*)malloc(mat->_columns * sizeof(double));
  }

  // inicializa o identificador da matriz, para rastreamento
  mat->_id = id;
}

void inicializaMatrizNula(mat_tipo* mat)
// Descricao: inicializa mat com valores nulos
// Entrada: mat
// Saida: mat
{
  // inicializa todos os elementos da matriz com 0, por seguranca
  for (int i = 0; i < mat->_rows; i++) {
    for (int j = 0; j < mat->_columns; j++) {
      mat->_m[i][j] = 0;
      ESCREVEMEMLOG((long int)(&(mat->_m[i][j])), sizeof(double), mat->_id);
    }
  }
}

void inicializaMatriz(mat_tipo* mat)
// Descricao: inicializa mat com valores aleatorios
// Entrada: mat
// Saida: mat
{
  // inicializa a matriz com valores nulos, por seguranca
  inicializaMatrizNula(mat);
  // inicializa a parte alocada da matriz com valores aleatorios
  for (int i = 0; i < mat->_rows; i++) {
    for (int j = 0; j < mat->_columns; j++) {
      mat->_m[i][j] = drand48() * INITRANDOMRANGE;
      ESCREVEMEMLOG((long int)(&(mat->_m[i][j])), sizeof(double), mat->_id);
    }
  }
}

double acessaMatriz(mat_tipo* mat)
// Descricao: acessa mat para fins de registro de acesso
// Entrada: mat
// Saida: mat
{
  double aux, s = 0.0;
  for (int i = 0; i < mat->_rows; i++) {
    for (int j = 0; j < mat->_columns; j++) {
      aux = mat->_m[i][j];
      s += aux;
      LEMEMLOG((long int)(&(mat->_m[i][j])), sizeof(double), mat->_id);
    }
  }
  return s;  // apenas para evitar que acesso seja eliminado
}

void imprimeMatriz(mat_tipo* mat)
// Descricao: imprime a matriz com a identificacao de linhas e colunas
// Entrada: mat
// Saida: impressao na saida padrao (stdout)
{
  // imprime os identificadores de coluna
  printf("%9s", " ");
  for (int j = 0; j < mat->_rows; j++)
    printf("%8d ", j);
  printf("\n");

  // imprime as linhas
  for (int i = 0; i < mat->_rows; i++) {
    printf("%8d ", i);
    for (int j = 0; j < mat->_columns; j++) {
      printf("%8.2f ", mat->_m[i][j]);
      LEMEMLOG((long int)(&(mat->_m[i][j])), sizeof(double), mat->_id);
    }
    printf("\n");
  }
}

void salvaMatriz(mat_tipo* mat, FILE* out)
// Descricao: salva a matriz em arquivo
// Entrada: mat
// Saida: out
{
  fprintf(out, "%d %d\n", mat->_rows, mat->_columns);

  // imprime as linhas
  for (int i = 0; i < mat->_rows; i++) {
    for (int j = 0; j < mat->_columns; j++) {
      fprintf(out, "%.6f ", mat->_m[i][j]);
      LEMEMLOG((long int)(&(mat->_m[i][j])), sizeof(double), mat->_id);
    }
    fprintf(out, "\n");
  }
}

void leMatriz(mat_tipo* mat, FILE* input, int id) {
  // Descricao: le de um arquivo as dimensoes e os elementos da matriz
  // Entradas: mat, input e id
  // Saida: mat

  // inicializa a matriz com valores nulos, por seguranca

  // le as dimensoes da matriz
  fscanf(input, "%d %d", &mat->_rows, &mat->_columns);

  erroAssert(mat->_rows > 0, "Dimensao nula");
  erroAssert(mat->_columns > 0, "Dimensao nula");

  mat->_m = NULL;

  // aloca memoria para o vetor de linhas
  mat->_m = (double**)malloc(mat->_rows * sizeof(double*));

  // alocando memoria para as colunas de cada linha
  for (int i = 0; i < mat->_rows; i++) {
    mat->_m[i] = (double*)malloc(mat->_columns * sizeof(double));
  }

  // inicializa o identificador da matriz, para rastreamento
  mat->_id = id;

  // inicia a matriz com valores nulos por segurança
  inicializaMatrizNula(mat);

  // le os valores de cada elemento
  for (int i = 0; i < mat->_rows; i++) {
    for (int j = 0; j < mat->_columns; j++) {
      fscanf(input, "%lf", &mat->_m[i][j]);
      ESCREVEMEMLOG((long int)(&(mat->_m[i][j])), sizeof(double), mat->_id);
    }
  }
}

/*
void escreveElemento(mat_tipo* mat, int x, int y, double v)
// Descricao: atribui o valor v ao elemento (x,y) de mat
// Entrada: mat, x, y, v
// Saida: mat
{
  // verifica se x e y sao validos
  erroAssert((x < 0) || (x >= mat->_rows), "Indice invalido");
  erroAssert((y < 0) || (y >= mat->_columns), "Indice invalido");

  mat->_m[x][y] = v;
  ESCREVEMEMLOG((long int)(&(mat->_m[x][y])), sizeof(double), mat->_id);
}
*/

/*
double leElemento(mat_tipo* mat, int x, int y)
// Descricao: retorna o elemento (x,y) de mat
// Entrada: mat, x, y
// Saida: mat[x][y]
{
  // verifica se x e y sao validos
  erroAssert((x < 0) || (x >= mat->_rows), "Indice invalido");
  erroAssert((y < 0) || (y >= mat->_columns), "Indice invalido");

  LEMEMLOG((long int)(&(mat->_m[x][y])), sizeof(double), mat->_id);
  return mat->_m[x][y];
}
*/

/*
void copiaMatriz(mat_tipo* src, mat_tipo* dst, int dst_id)
// Descricao: faz uma copia de src em dst
// Entrada: src, dst_id
// Saida: dst
{
  // cria novamente a matriz dst para ajustar as suas dimensoes
  criaMatriz(dst, src->_rows, src->_columns, dst_id);
  // inicializa a matriz dst como nula
  inicializaMatrizNula(dst);
  // copia os elementos da matriz src
  for (int i = 0; i < src->_rows; i++) {
    for (int j = 0; j < src->_columns; j++) {
      dst->_m[i][j] = src->_m[i][j];
      LEMEMLOG((long int)(&(src->_m[i][j])), sizeof(double), src->_id);
      ESCREVEMEMLOG((long int)(&(dst->_m[i][j])), sizeof(double), dst->_id);
    }
  }
}
*/

void somaMatrizes(mat_tipo* a, mat_tipo* b, mat_tipo* c)
// Descricao: soma as matrizes a e b e armazena o resultado em c
// Entrada: a, b
// Saida: c
{
  // verifica se as dimensoes das matrizes a e b sao as mesmas
  erroAssert(a->_rows == b->_rows, "Dimensoes incompativeis");
  erroAssert(a->_columns == b->_columns, "Dimensoes incompativeis");

  // inicializa a matriz c garantindo a compatibilidade das dimensoes
  criaMatriz(c, a->_rows, a->_columns, c->_id);
  inicializaMatrizNula(c);

  // faz a soma elemento a elemento
  for (int i = 0; i < a->_rows; i++) {
    for (int j = 0; j < a->_columns; j++) {
      c->_m[i][j] = a->_m[i][j] + b->_m[i][j];
      LEMEMLOG((long int)(&(a->_m[i][j])), sizeof(double), a->_id);
      LEMEMLOG((long int)(&(b->_m[i][j])), sizeof(double), b->_id);
      ESCREVEMEMLOG((long int)(&(c->_m[i][j])), sizeof(double), c->_id);
    }
  }
}

void multiplicaMatrizes(mat_tipo* a, mat_tipo* b, mat_tipo* c)
// Descricao: multiplica as matrizes a e b e armazena o resultado em c
// Entrada: a,b
// Saida: c
{
  // verifica a compatibilidade das dimensoes
  erroAssert(a->_columns == b->_rows, "Dimensoes incompativeis");

  // cria e inicializa a matriz c
  criaMatriz(c, a->_rows, b->_columns, c->_id);
  inicializaMatrizNula(c);

  // realiza a multiplicacao de matrizes
  for (int i = 0; i < c->_rows; i++) {
    for (int j = 0; j < c->_columns; j++) {
      for (int k = 0; k < a->_columns; k++) {
        c->_m[i][j] += a->_m[i][k] * b->_m[k][j];
        LEMEMLOG((long int)(&(a->_m[i][k])), sizeof(double), a->_id);
        LEMEMLOG((long int)(&(b->_m[k][j])), sizeof(double), b->_id);
        ESCREVEMEMLOG((long int)(&(c->_m[i][j])), sizeof(double), c->_id);
      }
    }
  }
}

void transpoeMatriz(mat_tipo* a)
// Descricao: transpoe a matriz a
// Entrada: a
// Saida: a
{
  int dim;

  // determina a maior dimensao entre tamx e tamy
  dim = (a->_rows > a->_columns ? a->_rows : a->_columns);

  // faz a transposicao como se a matriz fosse quadrada
  for (int i = 0; i < dim; i++) {
    for (int j = i + 1; j < dim; j++) {
      ELEMSWAP((a->_m[i][j]), (a->_m[j][i]));
      ESCREVEMEMLOG((long int)(&(a->_m[i][j])), sizeof(double), a->_id);
      ESCREVEMEMLOG((long int)(&(a->_m[j][i])), sizeof(double), a->_id);
    }
  }
  // inverte as dimensoes da matriz transposta
  ELEMSWAP(a->_rows, a->_columns);
}

void salvaResultado(mat_tipo* mat, FILE* result) {
  // Descricao: salva em um arquivo o resultado de uma determinada operacao
  // Entradas: mat e result
  // Saidas: result

  // salva as dimensoes da matriz
  fprintf(result, "%d %d\n", mat->_rows, mat->_columns);

  // salva os elementos da matriz
  for (int i = 0; i < mat->_rows; i++) {
    for (int j = 0; j < mat->_columns; j++) {
      fprintf(result, "%.6f ", mat->_m[i][j]);
      LEMEMLOG((long int)(&(mat->_m[i][j])), sizeof(double), mat->_id);
    }
    fprintf(result, "\n");
  }
}

void destroiMatriz(mat_tipo* a)
// Descricao: destroi a matriz a, que se torna inacessível
// Entrada: a
// Saida: a
{
  // apenas um aviso se a matriz for destruida mais de uma vez
  avisoAssert(a->_m != NULL, "Matriz já foi destruida");

  // desaloca a memoria alocada para a matriz

  for (int i = 0; i < a->_rows; i++) {
    // desaloca as colunas
    free(a->_m[i]);
  }
  // desaloca o vetor de linhas
  free(a->_m);
}
