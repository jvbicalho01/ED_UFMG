#ifndef MATH
#define MATH

#include "memlog.h"

typedef struct mat {
  double** _m;
  int _rows, _columns;
  int _id;
} mat_tipo;

void criaMatriz(mat_tipo* mat, int tx, int ty, int id);
void inicializaMatrizNula(mat_tipo* mat);
void inicializaMatriz(mat_tipo* mat);
double acessaMatriz(mat_tipo* mat);
void imprimeMatriz(mat_tipo* mat);
void salvaMatriz(mat_tipo* mat, FILE*);
void leMatriz(mat_tipo* mat, FILE*, int id);
/*
// void escreveElemento(mat_tipo* mat, int x, int y, double v);
// double leElemento(mat_tipo* mat, int x, int y);
//  void copiaMatriz(mat_tipo* src, mat_tipo* dst, int dst_id);
*/
void somaMatrizes(mat_tipo* a, mat_tipo* b, mat_tipo* c);
void multiplicaMatrizes(mat_tipo* a, mat_tipo* b, mat_tipo* c);
void transpoeMatriz(mat_tipo* a);
void salvaResultado(mat_tipo* mat, FILE*);
void destroiMatriz(mat_tipo* a);

#endif
