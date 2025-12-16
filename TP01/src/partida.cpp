#include "partida.hpp"

// adiciona um jogador ao vetor de jogadores
void Partida::addJogador(string nome, int dinheiro) {
  _jogadores[_num_jogadores_atuais] = Jogador(nome, dinheiro);
  _num_jogadores_atuais++;
}

// retorna um jogador
Jogador Partida::getJogador(string nome) {
  for (int i = 0; i < _num_jogadores_totais; i++) {
    if (_jogadores[i].getNome() == nome) {
      return _jogadores[i];
    }
  }

  erroAssert(false, "Jogador nao foi encontrado!");
}

void Partida::escreveResultadoRodada(FILE* output,
                                     bool vencedores[],
                                     int num_vencedores) {
  char* jogada_vencedora_char;
  char* nome_jogador_char;

  // faz uma copia da string para um vetor de char
  jogada_vencedora_char = &_nome_jogada_vencedora[0];
  // escreve o resultado da rodada
  fprintf(output, "%d %d %s\n", num_vencedores, _premio / num_vencedores,
          jogada_vencedora_char);

  for (int i = 0; i < _num_jogadores_totais; i++) {
    if (vencedores[i] == true) {
      // faz uma copia da string para um vetor de char
      nome_jogador_char = &_jogadores[i].getNome()[0];
      // escreve o(s) vencedor(es) da rodada
      fprintf(output, "%s\n", nome_jogador_char);
    }
  }
}

void Partida::avaliaRodada(FILE* output) {
  if (_rodada_valida == false) {
    fprintf(output, "0 0 I\n");
    _nome_jogada_vencedora = "";
    _premio = 0;

    for (int i = 0; i < _num_jogadores_totais; i++) {
      _jogadores[i].setAposta(0, 0);
    }
    return;
  }

  int num_vencedores = 0;
  int maior_carta_jogada = 0;
  int maior_carta_avulsa = 0;

  bool vencedores[_num_jogadores_totais] = {false};

  int pontuacao_atual = 0;
  int maior_pontuacao = 0;

  for (int i = 0; i < num_vencedores; i++) {
    _jogadores[i].pagaAposta();
    _jogadores[i].setAposta(0, 0);
  }

  for (int i = 0; i < _num_jogadores_totais; i++) {
    pontuacao_atual = _jogadores[i].pontuacaoMao();

    if (pontuacao_atual > maior_pontuacao) {
      for (int j = 0; j < i; j++) {
        vencedores[j] = false;
      }
      maior_pontuacao = pontuacao_atual;
      vencedores[i] = true;
      num_vencedores = 1;
    } else if (pontuacao_atual == maior_pontuacao) {
      vencedores[i] = true;
      num_vencedores++;
    }
  }

  if (num_vencedores > 0) {
    for (int i = 0; i < _num_jogadores_totais; i++) {
      if (vencedores[i] == true) {
        if (_jogadores[i].getMaiorCartaJogada() > maior_carta_jogada) {
          for (int j = 0; j < i; j++) {
            if (vencedores[j] == true) {
              vencedores[j] = false;
              num_vencedores--;
            }
          }
          maior_carta_jogada = _jogadores[i].getMaiorCartaJogada();
        } else if (_jogadores[i].getMaiorCartaJogada() < maior_carta_jogada) {
          vencedores[i] = false;
          num_vencedores--;
        }
      }
    }
  }

  if (num_vencedores > 0) {
    for (int i = 0; i < _num_jogadores_totais; i++) {
      if (vencedores[i] == true) {
        if (_jogadores[i].getMaiorCartaAvulsa() > maior_carta_avulsa) {
          for (int j; j < i; j++) {
            if (vencedores[j] == true) {
              vencedores[j] = false;
              num_vencedores--;
            }
          }
          maior_carta_avulsa = _jogadores[i].getMaiorCartaAvulsa();
        } else if (_jogadores[i].getMaiorCartaAvulsa() < maior_carta_avulsa) {
          vencedores[i] = false;
          num_vencedores--;
        }
      }
    }
  }
  switch (maior_pontuacao) {
    case 10:
      _nome_jogada_vencedora = "RSF";
      break;

    case 9:
      _nome_jogada_vencedora = "SF";
      break;

    case 8:
      _nome_jogada_vencedora = "FK";
      break;

    case 7:
      _nome_jogada_vencedora = "FH";
      break;

    case 6:
      _nome_jogada_vencedora = "F";
      break;

    case 5:
      _nome_jogada_vencedora = "S";
      break;

    case 4:
      _nome_jogada_vencedora = "TK";
      break;

    case 3:
      _nome_jogada_vencedora = "TP";
      break;

    case 2:
      _nome_jogada_vencedora = "OP";
      break;

    case 1:
      _nome_jogada_vencedora = "HC";
      break;

    default:
      _nome_jogada_vencedora = "I";
      break;
  }

  for (int i = 0; i < _num_jogadores_totais; i++) {
    if (vencedores[i] == true) {
      _jogadores[i].recebePremio(_premio / num_vencedores);
    }
  }

  escreveResultadoRodada(output, vencedores, num_vencedores);
}

void Partida::ordenaJogadores() {
  Jogador aux;
  for (int i = 0; i < _num_jogadores_totais - 1; i++) {
    for (int j = 0; j < _num_jogadores_totais - i - 1; j++) {
      if (_jogadores[j].getDinheiro() < _jogadores[j + 1].getDinheiro()) {
        aux = _jogadores[j];
        _jogadores[j] = _jogadores[j + 1];
        _jogadores[j + 1] = aux;
      } else if (_jogadores[j].getDinheiro() ==
                 _jogadores[j + 1].getDinheiro()) {
        if (_jogadores[j].getNome().compare(_jogadores[j + 1].getNome()) > 0) {
          aux = _jogadores[j];
          _jogadores[j] = _jogadores[j + 1];
          _jogadores[j + 1] = aux;
        }
      }
    }
  }
}

void Partida::escreveResultadoFinal(FILE* output) {
  char* nome_jogador_char;

  fprintf(output, "####\n");

  for (int i = 0; i < _num_jogadores_totais; i++) {
    nome_jogador_char = &_jogadores[i].getNome()[0];

    fprintf(output, "%s %d\n", nome_jogador_char, _jogadores[i].getDinheiro());
  }
}

// limpa a mao de todos os jogadores da rodada
void Partida::limpaMaos() {
  for (int i = 0; i < _num_jogadores_totais; i++) {
    _jogadores[i].limpaMao();
  }
}

// faz toda a leitura do jogo
void Partida::leJogo() {
  FILE* input;
  FILE* output;

  int num_rodadas = 0, num_jogadas = 0;
  char carta_inteira[4];
  string copy_carta_inteira;
  char nome_char[100];
  string nome_str;
  // int tam_nome_str;
  int aposta;
  int numero_carta;
  char naipe;

  // abre o arquivo de entrada
  input = fopen("entrada.txt", "rt");
  erroAssert(input != NULL, "Erro na abertura do arquivo!");

  // abre o arquivo de saida
  output = fopen("saida.txt", "wt");
  erroAssert(output != NULL, "Erro na abertura do arquivo!");

  fscanf(input, "%d %d", &num_rodadas, &_dinheiro_inicial);

  for (int i = 0; i < num_rodadas; i++) {
    fscanf(input, "%d %d", &num_jogadas, &_pingo);

    //   se for a primeira rodada, cria um vetor de jogadores com o numero de
    //   jogadores da primeira rodada
    if (i == 0) {
      _num_jogadores_totais = num_jogadas;
      _jogadores = new Jogador[_num_jogadores_totais];
    }

    for (int j = 0; j < num_jogadas; j++) {
      fscanf(input, "%s", nome_char);
      nome_str = nome_char;

      // se for a primeira rodada, coloca todos os jogadores no vetor de
      // jogadores
      if (i == 0) {
        addJogador(nome_str, _dinheiro_inicial);
      }

      // jogador auxiliar para receber o jogador atual da jogada
      Jogador jogador_atual = getJogador(nome_str);

      fscanf(input, "%d", &aposta);

      jogador_atual.setAposta(0, 0);
      //  verifica se a rodada eh valida
      if (aposta % 50 != 0 || aposta == 0) {
        _rodada_valida = false;
      }
      if (!jogador_atual.setAposta(aposta, _pingo)) {
        _rodada_valida = false;
      }

      _premio += aposta;

      // adiciona todas as cartas na mao do jogador
      for (int k = 0; k < NUM_CARTAS; k++) {
        fscanf(input, "%s", carta_inteira);
        copy_carta_inteira = carta_inteira;

        // pega o primeiro caracter da carta, converte para inteiro e coloca no
        // numero
        numero_carta = std::stoi(
            copy_carta_inteira.substr(0, copy_carta_inteira.size() - 1));

        // pega o segundo caracter da carta e coloca no naipe
        naipe = carta_inteira[copy_carta_inteira.size() - 1];
        jogador_atual.addCarta(numero_carta, naipe);
      }
    }

    // adiciona o pingo ao premio
    for (int j = 0; j < _num_jogadores_totais; j++) {
      if (_jogadores[j].pagaPingo(_pingo) == true) {
        _premio += _pingo;
      } else {
        _rodada_valida = false;
      }
    }

    // avalia o resultado da rodada
    avaliaRodada(output);

    // limpa a mao de todos os jogadores
    limpaMaos();

    // reseta a rodada
    _rodada_valida = true;
    _premio = 0;
  }

  // ordena o vetor de jogadores de acordo com o dinheiro
  ordenaJogadores();

  // escreve os resultados finais
  escreveResultadoFinal(output);

  // apaga o vetor de jogadores
  delete[] _jogadores;  //!!!!!aqui esta o problema!!!!

  // fecha os arquivos
  fclose(input);
  fclose(output);
}
