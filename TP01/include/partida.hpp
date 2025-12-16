#ifndef PARTIDA
#define PARTIDA

#include "jogador.hpp"

#include <cstring>
#include <iostream>
#include <string>

class Partida {
 private:
  int _dinheiro_inicial;
  int _num_jogadores_totais;
  int _num_jogadores_atuais;
  int _pingo;
  int _premio;
  bool _rodada_valida;
  std::string _nome_jogada_vencedora;

  Jogador* _jogadores;

 public:
  Partida()
      : _dinheiro_inicial(0),
        _num_jogadores_totais(0),
        _num_jogadores_atuais(0),
        _pingo(0),
        _premio(0),
        _rodada_valida(true),
        _nome_jogada_vencedora(""),
        _jogadores(nullptr){};
  // constructor padrao

  void setDinheiroInicial(int dinheiro_inicial);
  void addJogador(string nome, int dinheiro);

  Jogador getJogador(string nome);

  void ordenaJogadores();
  // fazer
  void avaliaRodada(FILE* output);

  void escreveResultadoRodada(FILE* output,
                              bool vencedores[],
                              int num_vencedores);

  void escreveResultadoFinal(FILE* output);

  void limpaMaos();

  void leJogo();
};

#endif