CXX = g++
LIBS = 
SRC = src
OBJ = obj
INC = include
BIN = bin
OBJS = $(OBJ)/analisador.o $(OBJ)/palavra.o $(OBJ)/texto.o $(OBJ)/memlog.o
HDRS = $(INC)/msgassert.hpp $(INC)/memlog.hpp $(INC)/palavra.hpp $(INC)/texto.hpp  
CXXFLAGS = -Wall -c -I$(INC)
ANALISAMEM = ../analisamem/bin/analisamem

EXE = $(BIN)/tp2.exe

$(EXE): $(OBJS)
		$(CXX) -o $(EXE) $(OBJS) $(LIBS)

$(OBJ)/analisador.o: $(HDRS) $(SRC)/analisador.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/analisador.o $(SRC)/analisador.cpp

$(OBJ)/texto.o: $(HDRS) $(SRC)/texto.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/texto.o $(SRC)/texto.cpp

$(OBJ)/palavra.o: $(HDRS) $(SRC)/palavra.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/palavra.o $(SRC)/palavra.cpp

$(OBJ)/memlog.o: $(HDRS) $(SRC)/memlog.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/memlog.o $(SRC)/memlog.cpp

clean:
	rm -f $(EXE) $(OBJS) gmon.out