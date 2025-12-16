#include "texto.hpp"
#include "palavra.hpp"

void Texto::setOrdemLex(string ordem) {
  _ordem_lex = ordem;
}

void Texto::setNumPalavras(int num_palavras) {
  _num_palavras = num_palavras;
}

// adiciona uma palavra no final do vetor e incrementa a variavel
// '_num_palavras_unicas' para aumentar o tamanho do vetor
void Texto::addPalavra(string palavra) {
  _lista_palavras[_num_palavras_unicas] = Palavra(palavra);
  _num_palavras_unicas++;
}

// faz uma pesquisa sequencial no vetor para procurar uma determinada palavra,
// se encontrar retorna false, caso contrario retorna falso
bool Texto::procuraPalavra(string palavra) {
  bool encontrou = false;

  for (int i = 0; (!encontrou) && i < _num_palavras; i++) {
    if (_lista_palavras[i].getPalavra() == palavra) {
      encontrou = true;
    }
  }

  return encontrou;
}

//"rearranja" todas as palavras do vetor de acordo com a ordem lexicografica
// passada
void Texto::ordenaPalavras(string ordem) {
  for (int i = 0; i < _num_palavras; i++) {
    _lista_palavras[i].ordenaPalavra(ordem);
  }
}

void Texto::BubbleSort(Palavra* palavras, int n) {
  Palavra aux;
  for (int i = 0; i < n; i++) {
    for (int j = 1; j < n - 1; j++) {
      if (palavras[j - 1] > palavras[j]) {
        aux = palavras[j - 1];
        palavras[j - 1] = palavras[j];
        palavras[j] = aux;
      }
    }
  }
}

void Texto::insertionSort(Palavra* palavras, int esq, int dir, int n) {
  Palavra aux;

  int i, j;

  for (i = 1; i < n; i++) {
    aux = palavras[i];

    j = i - 1;

    while (j >= 0 && palavras[j] > aux) {
      palavras[j + 1] = palavras[j];
      j--;
    }
    palavras[j + 1] = aux;
  }
}

void Texto::Particao(int esq, int dir, int* i, int* j, Palavra* palavras) {
  Palavra aux_1, aux_2;

  *i = esq;
  *j = dir;

  aux_1 = palavras[(*i + *j) / 2];

  do {
    while (aux_1 > palavras[*i]) {
      (*i)++;
    }
    while (aux_1 < palavras[*j]) {
      (*j)--;
    }
    if (*i <= *j) {
      aux_2 = palavras[*i];
      palavras[*i] = palavras[*j];
      palavras[*j] = aux_2;
      (*i)++;
      (*j)--;
    }
  } while (*i <= *j);
}

void Texto::Ordena(int esq, int dir, Palavra* palavras) {
  int i, j;

  Particao(esq, dir, &i, &j, palavras);
  if (esq < j) {
    Ordena(esq, j, palavras);
  }
  if (i < dir) {
    Ordena(i, dir, palavras);
  }
}

void Texto::quickSort(Palavra* palavras, int n) {
  Ordena(0, n - 1, palavras);
}

// incrementa o numero de repeticoes de uma determinada palavra se ela ja tiver
// sido adicionada anteriormente
void Texto::incrementaPalavra(string palavra) {
  for (int i = 0; i < _num_palavras; i++) {
    if (_lista_palavras[i].getPalavra() == palavra) {
      _lista_palavras[i].incrementa();
    }
  }
}

// faz a leitura de todo o arquivo
void Texto::processaArquivo(ifstream& arq_input, ofstream& arq_output) {
  string str_aux;
  string ordem_entrada;

  arq_input >> str_aux;

  erroAssert(str_aux == "#ORDEM" || str_aux == "TEXTO",
             "#ORDEM ou #TEXTO nao encontrados!");

  // chama a funcao para fazer a leitura da ordem
  processaOrdem(arq_input, &ordem_entrada);

  // chama a funcao para fazer a leitura de todo o texto passado
  processaTexto(arq_input, &ordem_entrada);

  // chama a funcao responsavel por fazer a escrita dos resultados
  printOutput(arq_output);
}

void Texto::processaTexto(ifstream& arq_input, string* ordem_entrada) {
  string str_aux;
  stringstream ss_aux;
  int tamanho = 0;
  string teste_aux;

  // enquando ainda estiver lendo do arquivo
  while (arq_input >> str_aux) {
    // passa por cada palavra e transforma os caracteres maiusculos em
    // minusculos
    for (int i = str_aux.size() - 1; i >= 0; i--) {
      if (str_aux[i] >= 'A' && str_aux[i] <= 'Z') {
        str_aux[i] += 32;
      }

      // remove os caracteres invalidos de acordo com a especificacao
      if (ispunct(str_aux[i]) && str_aux[i] != '-') {
        str_aux.erase(i, 1);
      }
    }

    // remove o 'hifen' que nao deveria estar presente em algumas palavras
    if (str_aux[str_aux.size() - 1] == '-') {
      str_aux.erase(str_aux.size() - 1, 1);
    }

    // faz a contagem da quantidade de palavras presentes no texto
    tamanho++;

    // adiciona todas as palavra em uma variavel do tipo stringstream
    ss_aux << str_aux << " ";
  }

  // define o numero de palavras presentes (independente de repeticoes ou nao)
  setNumPalavras(tamanho);

  // aloca um vetor para armazenar as palavras
  _lista_palavras = new Palavra[_num_palavras];

  // percorre pela variavel do tipo stringstream e pega cada palavra
  while (getline(ss_aux, teste_aux, ' ')) {
    // primeiro verifica se a palavra ja foi adicionada ao vetor, se nao foi,
    // adiciona ao vetor, caso contrario, incrementa as repeticoes
    if (!procuraPalavra(teste_aux)) {
      addPalavra(teste_aux);
      // return;
    } else {
      incrementaPalavra(teste_aux);
    }
  }

  //"rearranja" todas as palavras de acordo com a ordem passada
  ordenaPalavras(*ordem_entrada);

  // BubbleSort(_lista_palavras, _num_palavras);

  // insertionSort(_lista_palavras, _num_palavras);

  // ordena as palavras
  quickSort(_lista_palavras, _num_palavras);

  // deleta o vetor que foi alocado
  delete[] _lista_palavras;
}

// faz a leitura da ordem passada
void Texto::processaOrdem(ifstream& arq_input, string* ordem_entrada) {
  string str_aux;
  while (arq_input >> str_aux) {
    if (str_aux == "#TEXTO") {
      return;
    }
    // tranforma os caracteres em minusculos
    if (str_aux[0] >= 'A' && str_aux[0] <= 'Z') {
      str_aux[0] += 32;
    }
    // adiciona cada caracter da ordem em uma string que armazenara a ordem
    // lexicografica
    *ordem_entrada += str_aux;
  }
}

// printa no arquivo as saidas necessarias
void Texto::printOutput(ofstream& output) {
  for (int i = 0; i < _num_palavras; i++) {
    if (_lista_palavras[i].getRepeticoes() > 0) {
      output << _lista_palavras[i].getPalavra() << " "
             << _lista_palavras[i].getRepeticoes() << endl;
    }
  }
  output << "#FIM" << endl;
}