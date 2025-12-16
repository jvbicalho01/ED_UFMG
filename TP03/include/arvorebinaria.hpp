#ifndef ARVOREBINARIA_HPP
#define ARVOREBINARIA_HPP

#include "node.hpp"

#include "memlog.hpp"
#include "msgassert.hpp"

class ArvoreBinaria {
 private:
  Node* _raiz;

  Node* InsereRecursivo(Node* p, Email entrada);
  void ApagaRecursivo(Node* p);
  Node* PesquisaRecursivo(Node* p, Email chave);
  Node* RemoveRecursivo(Node*& p, Email chave);
  void Antecessor(Node* q, Node*& r);
  Node* Sucessor(Node* p);

 public:
  ArvoreBinaria();
  ~ArvoreBinaria();
  void Insere(Email entrada);
  Node* Pesquisa(Email chave);
  void Remove(Email entrada);

  void Limpa();

  friend class Hash;
};

#endif