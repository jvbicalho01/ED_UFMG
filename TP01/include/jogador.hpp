#ifndef JOGADOR
#define JOGADOR

#include "carta.hpp"

#include <iostream>
#include <string>

using std::string;

class Jogador {
 public:
  Jogador()
      : _nome(""),
        _dinheiro(0),
        _aposta(0),
        _maior_carta_jogada(0),
        _maior_carta_avulsa(0){};  // constructor padrao
  Jogador(string nome, int dinheiro);

  Jogador& operator=(const Jogador& outro_jogador);

  void setNome(string nome);
  void setDinheiro(int dinheiro);

  string getNome();
  int getDinheiro();

  int getMaiorCartaJogada();
  int getMaiorCartaAvulsa();

  void addCarta(int numero, char naipe);
  int maiorCarta();

  bool setAposta(int valor, int pingo);
  int getAposta();
  void pagaAposta();
  bool pagaPingo(int pingo);

  void recebePremio(int premio);

  bool jogadaValida();

  // possibilidades de jogadas
  bool RoyalStraightFlush();
  bool StraightFlush();
  bool FourOfAKind();
  bool FullHouse();
  bool Flush();
  bool Straight();
  bool ThreeoOfaAKind();
  bool TwoPairs();
  bool OnePair();
  bool HighCard();

  int pontuacaoMao();

  void limpaMao();

 private:
  string _nome;
  int _dinheiro;
  int _aposta;
  Carta _mao[NUM_CARTAS];
  int _maior_carta_jogada;
  int _maior_carta_avulsa;
  int _pontuacao_rodada;

  friend class Partida;
};

#endif