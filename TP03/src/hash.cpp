#include "hash.hpp"

Hash::Hash(int M) {
  _tam_tabela = M;
  _tabela = new ArvoreBinaria[_tam_tabela];
}

Hash::~Hash() {
  delete[] _tabela;
}

int Hash::funcaoHash(int U) {
  return (U % _tam_tabela);
}

void Hash::insere(Email entrada) {
  int pos = funcaoHash(entrada.getDestinatario());
  _tabela[pos].Insere(entrada);
}

void Hash::remove(Email entrada) {
  int pos = funcaoHash(entrada.getDestinatario());

  _tabela[pos].Remove(entrada);
}

Email Hash::consulta(Email entrada) {
  int pos = funcaoHash(entrada.getDestinatario());
  Node* aux = _tabela[pos].Pesquisa(entrada);

  if (aux != nullptr) {
    return aux->getData();

  } else {
    return Email(entrada.getDestinatario(), entrada.getEmailID(), 0,
                 "MENSAGEM INEXISTENTE");
  }
}

bool Hash::temElemento(Email entrada) {
  int pos = funcaoHash(entrada.getDestinatario());

  if (_tabela[pos].Pesquisa(entrada)) {
    return true;
  } else {
    return false;
  }
}