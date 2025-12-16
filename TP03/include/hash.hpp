#ifndef HASH_HPP
#define HASH_HPP

#include "arvorebinaria.hpp"

#include "memlog.hpp"
#include "msgassert.hpp"

class Hash {
 private:
  int _tam_tabela;
  ArvoreBinaria* _tabela;

 public:
  Hash(int M);
  ~Hash();

  int funcaoHash(int U);

  void insere(Email entrada);
  void remove(Email entrada);
  Email consulta(Email entrada);
  bool temElemento(Email entrada);
};

#endif