#include "email.hpp"

Email::Email(int destinatario,
             int email_id,
             int num_palavras,
             string mensagem) {
  _destinatario = destinatario;
  _email_id = email_id;
  _num_palavras = num_palavras;
  _mensagem = mensagem;
}

Email::Email(int destinatario, int email_id) {
  _destinatario = destinatario;
  _email_id = email_id;
  _num_palavras = 0;
  _mensagem = "";
}

int Email::getDestinatario() {
  return _destinatario;
}

int Email::getEmailID() {
  return _email_id;
}

int Email::getNumPalavras() {
  return _num_palavras;
}

string Email::getMensagem() {
  return _mensagem;
}

Email& Email::operator=(const Email& outro_email) {
  _destinatario = outro_email._destinatario;
  _email_id = outro_email._email_id;
  _num_palavras = outro_email._num_palavras;
  _mensagem = outro_email._mensagem;

  return *this;
}

bool Email::operator<(const Email& outro_email) {
  if (_email_id < outro_email._email_id) {
    return true;
  } else {
    return false;
  }
}

bool Email::operator>(const Email& outro_email) {
  if (_email_id > outro_email._email_id) {
    return true;
  } else {
    return false;
  }
}

bool Email::operator==(const Email& outro_email) {
  if (_email_id == outro_email._email_id &&
      _destinatario == outro_email._destinatario) {
    return true;
  } else {
    return false;
  }
}
