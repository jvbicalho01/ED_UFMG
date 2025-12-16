#ifndef EMAIL_HPP
#define EMAIL_HPP

#include "memlog.hpp"
#include "msgassert.hpp"

#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;

class Email {
 private:
  int _destinatario;
  int _email_id;
  int _num_palavras;
  string _mensagem;

 public:
  Email() : _destinatario(0), _email_id(0), _num_palavras(0), _mensagem(""){};
  Email(int destinatario, int email_id, int num_palavras, string mensagem);
  Email(int destinatario, int email_id);

  void setDestinatario(int destinatario);
  void setEmailID(int email_id);
  void setNumPalavras(int num_palavras);
  void setMensagem(string mensagem);

  int getDestinatario();
  int getEmailID();
  int getNumPalavras();
  string getMensagem();

  Email& operator=(const Email& outro_email);

  bool operator<(const Email& outro_email);
  bool operator>(const Email& outro_email);
  bool operator==(const Email& outro_email);
};

#endif