#include "arvorebinaria.hpp"

ArvoreBinaria::ArvoreBinaria() {
  _raiz = nullptr;
}

void ArvoreBinaria::Insere(Email entrada) {
  _raiz = InsereRecursivo(_raiz, entrada);
}

Node* ArvoreBinaria::InsereRecursivo(Node* p, Email entrada) {
  if (p == nullptr) {
    Node* new_node = new Node(entrada);
    return new_node;
  } else {
    if (entrada < p->_data) {
      p->_esq = InsereRecursivo(p->_esq, entrada);
    } else {
      p->_dir = InsereRecursivo(p->_dir, entrada);
    }
  }
  return p;
}

Node* ArvoreBinaria::Pesquisa(Email chave) {
  return PesquisaRecursivo(_raiz, chave);
}

Node* ArvoreBinaria::PesquisaRecursivo(Node* p, Email chave) {
  // retorna se achar algum nulo ou que tem uma chave igual
  if (p == nullptr || p->_data == chave) {
    return p;
  }
  // procura na sub-arvore da esquerda
  if (chave < p->_data) {
    return PesquisaRecursivo(p->_esq, chave);
  }
  // pesquisa na sub-arvore da direita
  else {
    return PesquisaRecursivo(p->_dir, chave);
  }
}

void ArvoreBinaria::Remove(Email entrada) {
  _raiz = RemoveRecursivo(_raiz, entrada);
}

Node* ArvoreBinaria::RemoveRecursivo(Node*& p, Email chave) {
  if (p == nullptr)
    return nullptr;
  // se a chave for menor, procura na sub-arvore da esquerda para remover
  if (chave < p->getData())
    p->_esq = RemoveRecursivo(p->_esq, chave);
  // se a chave for maior, procura na sub-arvore da direita para remover
  else if (chave > p->getData()) {
    p->_dir = RemoveRecursivo(p->_dir, chave);
  }
  // se achou a chave para remover, verifica se possui 1, 2 ou nenhu filho
  else {
    Node* aux_dir = p->_dir;  // no auxiliar para a funcao de Sucessor
    // se tiver apenas o filho da esquerda, remove o no, e altera os ponteiros
    // para reorganizar a arvore
    if (p->_dir == nullptr) {
      Node* aux_esq = p->_esq;
      delete p;
      p = aux_esq;
    }
    // se tiver apenas o filho da direita, remove o no e altera os ponteiros
    //  para reorganizar a arvore
    else if (p->_esq == nullptr) {
      delete p;
      p = aux_dir;
    }
    // se tiver dois filhos, vai para a sub-arvore da direita para procurar o
    // sucessor, ou seja, o menor no da sub-arvore da direita. remove o no e faz
    // as alteracoes necessarias nos ponteiros para reorganizar a arvore
    else {
      aux_dir = Sucessor(aux_dir);
      p->setData(aux_dir->getData());
      p->_dir = RemoveRecursivo(p->_dir, aux_dir->getData());
    }
  }
  return p;
}

void ArvoreBinaria::Antecessor(Node* q, Node*& r) {
  if (r->_dir != nullptr) {
    Antecessor(q, r->_dir);
    return;
  }
  q->setData(r->getData());
  q = r;
  r = r->_esq;
  delete q;
}

// procura o menor no da sub-arvore da direita passada
Node* ArvoreBinaria::Sucessor(Node* p) {
  Node* atual = p;

  while (atual->_esq != nullptr) {
    atual = atual->_esq;
  }

  return atual;
}

ArvoreBinaria::~ArvoreBinaria() {
  Limpa();
}

void ArvoreBinaria::Limpa() {
  ApagaRecursivo(_raiz);
  _raiz = nullptr;
}

void ArvoreBinaria::ApagaRecursivo(Node* p) {
  if (p != nullptr) {
    ApagaRecursivo(p->_esq);
    ApagaRecursivo(p->_dir);
    delete p;
  }
}