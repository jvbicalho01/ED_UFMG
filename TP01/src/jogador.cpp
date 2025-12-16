#include "jogador.hpp"

// constructor para o jogador
Jogador::Jogador(string nome, int dinheiro) {
  _nome = nome;
  _dinheiro = dinheiro;
  _aposta = 0;
}

Jogador& Jogador::operator=(const Jogador& outro_jogador) {
  if (this == &outro_jogador) {
    return *this;
  }
  _nome = outro_jogador._nome;
  _dinheiro = outro_jogador._dinheiro;
  _aposta = outro_jogador._aposta;
  _maior_carta_avulsa = outro_jogador._maior_carta_avulsa;
  _maior_carta_jogada = outro_jogador._maior_carta_jogada;

  for (int i = 0; i < NUM_CARTAS; i++) {
    _mao[i]._numero = outro_jogador._mao[i]._numero;
    _mao[i]._naipe = outro_jogador._mao[i]._naipe;
  }

  return *this;
}

// define o nome do jogador
void Jogador::setNome(string nome) {
  _nome = nome;
}

// define o dinheiro inicial do jogador
void Jogador::setDinheiro(int dinheiro) {
  _dinheiro = dinheiro;
}

// retorna o nome do jogador
string Jogador::getNome() {
  return _nome;
}

// retorna o dinheiro que o jogador possui
int Jogador::getDinheiro() {
  return _dinheiro;
}

// retorna a maior carta que o jogador jogou em uma determinada jogada
int Jogador::getMaiorCartaJogada() {
  return _maior_carta_jogada;
}

int Jogador::getMaiorCartaAvulsa() {
  return _maior_carta_avulsa;
}

// insere a carta em ordem decrescente
void Jogador::addCarta(int numero, char naipe) {
  Carta nova_carta(naipe, numero);

  int indice = 0;
  int pos_insercao = 0;
  int pos_zero = 0;

  // procura a posicao de insercao
  for (indice = 0; nova_carta.getNumero() < _mao[indice].getNumero();
       indice++) {
    // pos_insercao = indice;
  }
  pos_insercao = indice;

  // encontra a primeira posicao onde o numero eh zero
  while (_mao[pos_zero].getNumero() != 0) {
    pos_zero++;
  }

  for (int i = pos_zero; i > pos_insercao; i--) {
    _mao[i] = _mao[i - 1];
  }

  _mao[pos_insercao] = nova_carta;
}

// retorna a maior carta que o jogador jogou em uma determinada jogada, como
// esta ordenado de forma decrescente, so retorna a primeira carta da mao
int Jogador::maiorCarta() {
  if (_mao[4].getNumero() != 0) {
    return _mao[0].getNumero();
  }
  return 0;
}

// define a aposta do jogador
bool Jogador::setAposta(int valor, int pingo) {
  if (_dinheiro - (pingo + valor) > 0) {
    _aposta = valor;
    return true;
  } else {
    return false;
  }
}

// retorna aposta
int Jogador::getAposta() {
  return _aposta;
}

// diminui do dinhero do jogador o valor do pingo de cada rodada
bool Jogador::pagaPingo(int pingo) {
  if (_dinheiro - pingo >= 0) {
    _aposta += pingo;
    return true;
  } else {
    return false;
  }
}

// remove do jogador a quantia referente a aposta e ao pingo somados
void Jogador::pagaAposta() {
  _dinheiro -= _aposta;
  _aposta = 0;
}

// adiciona o premio ao montante que o jogador possui
void Jogador::recebePremio(int premio) {
  _dinheiro += premio;
}

// verifica se a jogada eh valida
bool Jogador::jogadaValida() {
  for (int i = 0; i < NUM_CARTAS; i++) {
    if ((_mao[i].getNaipe() != 'P' && _mao[i].getNaipe() != 'E' &&
         _mao[i].getNaipe() != 'C' && _mao[i].getNaipe() != 'O') ||
        (_mao[i].getNumero() < 1 || _mao[i].getNumero() > 13)) {
      return false;
    }
  }
  return true;
}

bool Jogador::RoyalStraightFlush() {
  if ((_mao[0].getNumero() == 13 && _mao[1].getNumero() == 12 &&
       _mao[2].getNumero() == 11 && _mao[3].getNumero() == 10 &&
       _mao[4].getNumero() == 1) &&
      (_mao[0].getNaipe() == _mao[1].getNaipe() &&
       _mao[1].getNaipe() == _mao[2].getNaipe() &&
       _mao[2].getNaipe() == _mao[3].getNaipe() &&
       _mao[3].getNaipe() == _mao[4].getNaipe())) {
    _maior_carta_jogada = 14;
    _maior_carta_avulsa = 14;
    return true;
  } else {
    return false;
  }
}

bool Jogador::StraightFlush() {
  if ((_mao[0].getNumero() != 13 && _mao[4].getNumero() != 1) &&
      (_mao[0].getNumero() == _mao[1].getNumero() + 1 &&
       _mao[0].getNumero() == _mao[2].getNumero() + 2 &&
       _mao[0].getNumero() == _mao[3].getNumero() + 3 &&
       _mao[0].getNumero() == _mao[4].getNumero() + 4) &&
      (_mao[0].getNaipe() == _mao[1].getNaipe() &&
       _mao[1].getNaipe() == _mao[2].getNaipe() &&
       _mao[2].getNaipe() == _mao[3].getNaipe() &&
       _mao[3].getNaipe() == _mao[4].getNaipe())) {
    _maior_carta_jogada = _mao[0].getNumero();
    _maior_carta_avulsa = _mao[0].getNumero();
    return true;
  } else {
    return false;
  }
}

bool Jogador::FourOfAKind() {
  if (_mao[0].getNumero() == _mao[1].getNumero() &&
      _mao[1].getNumero() == _mao[2].getNumero() &&
      _mao[2].getNumero() == _mao[3].getNumero()) {
    _maior_carta_jogada = _mao[0].getNumero();
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = 14;
      _maior_carta_jogada = _mao[0].getNumero();
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[0].getNumero();
    }
    return true;
  }

  else if (_mao[1].getNumero() == _mao[2].getNumero() &&
           _mao[2].getNumero() == _mao[3].getNumero() &&
           _mao[3].getNumero() == _mao[4].getNumero()) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = 14;
      _maior_carta_avulsa = 14;
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[1].getNumero();
    }
    return true;
  } else {
    return false;
  }
}

bool Jogador::FullHouse() {
  if ((_mao[0].getNumero() == _mao[1].getNumero() &&
       _mao[1].getNumero() == _mao[2].getNumero()) &&
      (_mao[3].getNumero() == _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = 14;
      _maior_carta_jogada = _mao[0].getNumero();
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[0].getNumero();
    }
    return true;
  }

  else if ((_mao[0].getNumero() == _mao[1].getNumero()) &&
           (_mao[2].getNumero() == _mao[3].getNumero() &&
            _mao[3].getNumero() == _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = 14;
      _maior_carta_jogada = _mao[0].getNumero();
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[2].getNumero();
    }
    return true;
  }

  else {
    return false;
  }
}

bool Jogador::Flush() {
  if (_mao[0].getNaipe() == _mao[1].getNaipe() &&
      _mao[1].getNaipe() == _mao[2].getNaipe() &&
      _mao[2].getNaipe() == _mao[3].getNaipe() &&
      _mao[3].getNaipe() == _mao[4].getNaipe()) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = _mao[4].getNumero();
      _maior_carta_avulsa = _mao[4].getNumero();
    } else {
      _maior_carta_jogada = _mao[0].getNumero();
      _maior_carta_avulsa = _mao[0].getNumero();
    }
    return true;
  } else {
    return false;
  }
}

bool Jogador::Straight() {
  if (_mao[0].getNumero() == _mao[1].getNumero() + 1 &&
      _mao[0].getNumero() == _mao[2].getNumero() + 1 &&
      _mao[0].getNumero() == _mao[3].getNumero() + 3 &&
      _mao[0].getNumero() == _mao[4].getNumero() + 4) {
    _maior_carta_jogada = _mao[0].getNumero();
    _maior_carta_avulsa = _mao[0].getNumero();

    return true;
  } else {
    return false;
  }
}

bool Jogador::ThreeoOfaAKind() {
  if ((_mao[0].getNumero() == _mao[1].getNumero() &&
       _mao[1].getNumero() == _mao[2].getNumero()) &&
      (_mao[3].getNumero() != _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = _mao[0].getNumero();
      _maior_carta_avulsa = 14;
    } else {
      _maior_carta_jogada = _mao[0].getNumero();
      _maior_carta_avulsa = _mao[0].getNumero();
    }
    return true;
  }

  else if ((_mao[1].getNumero() == _mao[2].getNumero() &&
            _mao[2].getNumero() == _mao[3].getNumero()) &&
           (_mao[0].getNumero() != _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = _mao[1].getNumero();
      _maior_carta_avulsa = 14;
    } else {
      _maior_carta_jogada = _mao[1].getNumero();
      _maior_carta_avulsa = _mao[0].getNumero();
    }
    return true;
  }

  else if ((_mao[2].getNumero() == _mao[3].getNumero() &&
            _mao[3].getNumero() == _mao[4].getNumero()) &&
           (_mao[0].getNumero() != _mao[1].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = 14;
      _maior_carta_avulsa = 14;
    } else {
      _maior_carta_jogada = 14;
      _maior_carta_avulsa = _mao[0].getNaipe();
    }
    return true;
  }

  else {
    return false;
  }
}

bool Jogador::TwoPairs() {
  if (_mao[0].getNumero() == _mao[1].getNumero() &&
      _mao[2].getNumero() == _mao[3].getNumero()) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = 14;
      _maior_carta_avulsa = 14;
    } else {
      _maior_carta_jogada = _mao[0].getNumero();
      _maior_carta_avulsa = _mao[0].getNumero();
    }
    return true;
  }

  else if (_mao[0].getNumero() == _mao[1].getNumero() &&
           _mao[3].getNumero() == _mao[4].getNumero()) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = 14;
      _maior_carta_avulsa = 14;
    } else {
      _maior_carta_jogada = _mao[0].getNumero();
      _maior_carta_avulsa = _mao[0].getNumero();
    }
    return true;
  }

  else if (_mao[1].getNumero() == _mao[2].getNumero() &&
           _mao[3].getNumero() == _mao[4].getNumero()) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_jogada = 14;
      _maior_carta_avulsa = 14;
    } else {
      _maior_carta_jogada = _mao[1].getNumero();
      _maior_carta_avulsa = _mao[0].getNumero();
    }
    return true;
  }

  else {
    return false;
  }
}

bool Jogador::OnePair() {
  if ((_mao[0].getNumero() == _mao[1].getNumero()) &&
      (_mao[2].getNumero() != _mao[3].getNumero() &&
       _mao[2].getNumero() != _mao[4].getNumero() &&
       _mao[3].getNumero() != _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = _mao[4].getNumero();
      _maior_carta_jogada = _mao[0].getNumero();
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[0].getNumero();
    }
    return true;
  }

  else if ((_mao[1].getNumero() == _mao[2].getNumero()) &&
           (_mao[0].getNumero() != _mao[3].getNumero() &&
            _mao[0].getNumero() != _mao[4].getNumero() &&
            _mao[3].getNumero() != _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = 14;
      _maior_carta_jogada = _mao[1].getNumero();
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[1].getNumero();
    }
    return true;
  }

  else if ((_mao[2].getNumero() == _mao[3].getNumero()) &&
           (_mao[0].getNumero() != _mao[1].getNumero() &&
            _mao[0].getNumero() != _mao[4].getNumero() &&
            _mao[1].getNumero() != _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = 14;
      _maior_carta_jogada = _mao[2].getNumero();
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[2].getNumero();
    }
    return true;
  }

  else if ((_mao[3].getNumero() == _mao[4].getNumero()) &&
           (_mao[0].getNumero() != _mao[1].getNumero() &&
            _mao[0].getNumero() != _mao[2].getNumero() &&
            _mao[1].getNumero() != _mao[2].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = 14;
      _maior_carta_jogada = _mao[3].getNumero();
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[3].getNumero();
    }
    return true;
  }

  else {
    return false;
  }
}

bool Jogador::HighCard() {
  if ((_mao[0].getNumero() != _mao[1].getNumero() &&
       _mao[0].getNumero() != _mao[2].getNumero() &&
       _mao[0].getNumero() != _mao[3].getNumero() &&
       _mao[0].getNumero() != _mao[4].getNumero()) &&
      (_mao[1].getNumero() != _mao[2].getNumero() &&
       _mao[1].getNumero() != _mao[3].getNumero() &&
       _mao[1].getNumero() != _mao[4].getNumero()) &&
      (_mao[2].getNumero() != _mao[3].getNumero() &&
       _mao[2].getNumero() != _mao[4].getNumero()) &&
      (_mao[3].getNumero() != _mao[4].getNumero())) {
    if (_mao[4].getNumero() == 1) {
      _maior_carta_avulsa = 14;
      _maior_carta_jogada = 14;
    } else {
      _maior_carta_avulsa = _mao[0].getNumero();
      _maior_carta_jogada = _mao[0].getNumero();
    }
    return true;
  } else {
    return false;
  }
}

int Jogador::pontuacaoMao() {
  bool is_rsf = RoyalStraightFlush();
  bool is_sf = StraightFlush();
  bool is_fk = FourOfAKind();
  bool is_fh = FullHouse();
  bool is_f = Flush();
  bool is_s = Straight();
  bool is_tk = ThreeoOfaAKind();
  bool is_tp = TwoPairs();
  bool is_op = OnePair();
  bool is_hc = HighCard();

  if (jogadaValida() == false) {
    return 0;
  } else if (is_rsf == true) {
    return 10;
  } else if (is_sf == true) {
    return 9;
  } else if (is_fk == true) {
    return 8;
  } else if (is_fh == true) {
    return 7;
  } else if (is_f == true) {
    return 6;
  } else if (is_s == true) {
    return 5;
  } else if (is_tk == true) {
    return 4;
  } else if (is_tp == true) {
    return 3;
  } else if (is_op == true) {
    return 2;
  } else if (is_hc == true) {
    return 1;
  } else {
    return 0;
  }
}

// limpa a mao do jogador
void Jogador::limpaMao() {
  for (int i = 0; i < NUM_CARTAS; i++) {
    _mao[i].setNaipe('z');
    _mao[i].setNumero(0);
  }
  _maior_carta_jogada = 0;
  _maior_carta_avulsa = 0;
}