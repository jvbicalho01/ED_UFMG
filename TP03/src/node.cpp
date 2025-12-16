#include "node.hpp"

Node::Node() {
  _dir = nullptr;
  _esq = nullptr;
  _data = Email();
}

Node::Node(Email entrada) {
  _dir = nullptr;
  _esq = nullptr;
  _data = Email(entrada.getDestinatario(), entrada.getEmailID(),
                entrada.getNumPalavras(), entrada.getMensagem());
}

Email Node::getData() {
  return _data;
}

void Node::setData(Email nova_entrada) {
  _data = nova_entrada;
}