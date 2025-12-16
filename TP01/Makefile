CXX = g++
LIBS = 
SRC = src
OBJ = obj
INC = include
BIN = bin
OBJS = $(OBJ)/poker.o $(OBJ)/carta.o $(OBJ)/jogador.o $(OBJ)/partida.o $(OBJ)/memlog.o
HDRS = $(INC)/msgassert.hpp $(INC)/carta.hpp $(INC)/jogador.hpp $(INC)/partida.hpp $(INC)/memlog.hpp 
CXXFLAGS = -Wall -c -I$(INC)
ANALISAMEM = ../analisamem/bin/analisamem

EXE = $(BIN)/tp1.exe

$(EXE): $(OBJS)
		$(CXX) -o $(EXE) $(OBJS) $(LIBS)

$(OBJ)/poker.o: $(HDRS) $(SRC)/poker.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/poker.o $(SRC)/poker.cpp

$(OBJ)/partida.o: $(HDRS) $(SRC)/partida.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/partida.o $(SRC)/partida.cpp

$(OBJ)/jogador.o: $(HDRS) $(SRC)/jogador.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/jogador.o $(SRC)/jogador.cpp

$(OBJ)/carta.o: $(HDRS) $(SRC)/carta.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/carta.o $(SRC)/carta.cpp

$(OBJ)/memlog.o: $(HDRS) $(SRC)/memlog.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/memlog.o $(SRC)/memlog.cpp

clean:
	rm -f $(EXE) $(OBJS) gmon.out