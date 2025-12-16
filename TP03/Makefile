CXX = g++
LIBS = 
SRC = src
OBJ = obj
INC = include
BIN = bin
OBJS = $(OBJ)/servidor.o $(OBJ)/email.o $(OBJ)/node.o $(OBJ)/arvorebinaria.o $(OBJ)/hash.o $(OBJ)/memlog.o
HDRS = $(INC)/msgassert.hpp $(INC)/memlog.hpp $(INC)/email.hpp $(INC)/node.hpp $(INC)/arvorebinaria.hpp $(INC)/hash.hpp
CXXFLAGS = -Wall -c -I$(INC)
ANALISAMEM = ../analisamem/bin/analisamem

EXE = $(BIN)/tp3.exe

$(EXE): $(OBJS)
		$(CXX) -o $(EXE) $(OBJS) $(LIBS)

$(OBJ)/servidor.o: $(HDRS) $(SRC)/servidor.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/servidor.o $(SRC)/servidor.cpp

$(OBJ)/hash.o: $(HDRS) $(SRC)/hash.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/hash.o $(SRC)/hash.cpp

$(OBJ)/arvorebinaria.o: $(HDRS) $(SRC)/arvorebinaria.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/arvorebinaria.o $(SRC)/arvorebinaria.cpp

$(OBJ)/node.o: $(HDRS) $(SRC)/node.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/node.o $(SRC)/node.cpp

$(OBJ)/email.o: $(HDRS) $(SRC)/email.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/email.o $(SRC)/email.cpp

$(OBJ)/memlog.o: $(HDRS) $(SRC)/memlog.cpp
		$(CXX) $(CXXFLAGS) -o $(OBJ)/memlog.o $(SRC)/memlog.cpp

clean:
	rm -f $(EXE) $(OBJS) gmon.out