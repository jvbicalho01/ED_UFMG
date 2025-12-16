#ifndef NODE_HPP
#define NODE_HPP

#include "email.hpp"

#include "memlog.hpp"
#include "msgassert.hpp"

class Node {
 private:
  Email _data;
  Node* _esq;
  Node* _dir;
  // int _altura;

 public:
  Node();
  Node(Email entrada);
  Email getData();
  void setData(Email nova_entrada);

  friend class ArvoreBinaria;
};

#endif