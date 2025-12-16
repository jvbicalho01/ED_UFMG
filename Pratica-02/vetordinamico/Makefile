#---------------------------------------------------------------------
# Arquivo	: Makefile
# Conteúdo	: compilar o programa vetop
# Autor		: Wagner Meira Jr. (meira@dcc.ufmg.br)
# Histórico	: 2022-04-01 - arquivo criado
#---------------------------------------------------------------------
# Opções	: make all - compila tudo
#               : make mem - gera arquivos de registro de acesso
#               : make prof - faz medidas de tempo de desempenho
#               : make gprof - ilustra uso do gprof para depuração
#		: make clean - remove objetos e executável
#---------------------------------------------------------------------

CC = gcc
LIBS = -lm
SRC = src
OBJ = obj
INC = include
BIN = bin
OBJS = $(OBJ)/vetop.o $(OBJ)/vet.o $(OBJ)/memlog.o
HDRS = $(INC)/vet.h $(INC)/memlog.h $(INC)/msgassert.h
CFLAGS = -pg -Wall -c -I$(INC)
ANALISAMEM = ../analisamem/bin/analisamem

EXE = $(BIN)/vetop

all:  mem perf gprof

mem: $(EXE)
	$(EXE) -d 20 -s -p /tmp/somalog.out -l 
	rm -rf /tmp/somadin
	mkdir /tmp/somadin
	$(ANALISAMEM) -i /tmp/somalog.out -p /tmp/somadin/somadin
	$(EXE) -d 20 -i -p /tmp/internolog.out -l 
	rm -rf /tmp/internodin
	mkdir /tmp/internodin
	$(ANALISAMEM) -i /tmp/internolog.out -p /tmp/internodin/internodin
	$(EXE) -d 20 -n -p /tmp/normalog.out -l 
	rm -rf /tmp/normadin
	mkdir /tmp/normadin
	$(ANALISAMEM) -i /tmp/normalog.out -p /tmp/normadin/normadin

perf: $(EXE)
	$(EXE) -d 1000000 -s -p /tmp/somadin/somadin1M.out
	$(EXE) -d 1000000 -i -p /tmp/internodin/internodin1M.out
	$(EXE) -d 1000000 -n -p /tmp/normadin/normadin1M.out
	$(EXE) -d 2000000 -s -p /tmp/somadin/somadin2M.out
	$(EXE) -d 2000000 -i -p /tmp/internodin/internodin2M.out
	$(EXE) -d 2000000 -n -p /tmp/normadin/normadin2M.out
	$(EXE) -d 3000000 -s -p /tmp/somadin/somadin3M.out
	$(EXE) -d 3000000 -i -p /tmp/internodin/internodin3M.out
	$(EXE) -d 3000000 -n -p /tmp/normadin/normadin3M.out
	$(EXE) -d 4000000 -s -p /tmp/somadin/somadin4M.out
	$(EXE) -d 4000000 -i -p /tmp/internodin/internodin4M.out
	$(EXE) -d 4000000 -n -p /tmp/normadin/normadin4M.out
	$(EXE) -d 5000000 -s -p /tmp/somadin/somadin5M.out
	$(EXE) -d 5000000 -i -p /tmp/internodin/internodin5M.out
	$(EXE) -d 5000000 -n -p /tmp/normadin/normadin5M.out

gprof: $(BIN)/vetop
	$(EXE) -d 5000000 -s -p /tmp/somadin/somadin5Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/somadin/somadin5Mgprof.txt
	$(EXE) -d 5000000 -i -p /tmp/internodin/internodin5Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/internodin/internodin5Mgprof.txt
	$(EXE) -d 5000000 -n -p /tmp/normadin/normadin5Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/normadin/normadin5Mgprof.txt

	$(EXE) -d 4000000 -s -p /tmp/somadin/somadin4Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/somadin/somadin4Mgprof.txt
	$(EXE) -d 4000000 -i -p /tmp/internodin/internodin4Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/internodin/internodin4Mgprof.txt
	$(EXE) -d 4000000 -n -p /tmp/normadin/normadin4Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/normadin/normadin4Mgprof.txt

	$(EXE) -d 3000000 -s -p /tmp/somadin/somadin3Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/somadin/somadin3Mgprof.txt
	$(EXE) -d 3000000 -i -p /tmp/internodin/internodin3Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/internodin/internodin3Mgprof.txt
	$(EXE) -d 3000000 -n -p /tmp/normadin/normadin3Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/normadin/normadin3Mgprof.txt

	$(EXE) -d 2000000 -s -p /tmp/somadin/somadin2Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/somadin/somadin2Mgprof.txt
	$(EXE) -d 2000000 -i -p /tmp/internodin/internodin2Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/internodin/internodin2Mgprof.txt
	$(EXE) -d 2000000 -n -p /tmp/normadin/normadin2Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/normadin/normadin2Mgprof.txt

	$(EXE) -d 1000000 -s -p /tmp/somadin/somadin1Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/somadin/somadin1Mgprof.txt
	$(EXE) -d 1000000 -i -p /tmp/internodin/internodin1Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/internodin/internodin1Mgprof.txt
	$(EXE) -d 1000000 -n -p /tmp/normadin/normadin1Mgprof.out 
	gprof $(EXE) gmon.out > /tmp/normadin/normadin1Mgprof.txt
	

$(BIN)/vetop: $(OBJS)
	$(CC) -pg -o $(BIN)/vetop $(OBJS) $(LIBS)

$(OBJ)/vetop.o: $(HDRS) $(SRC)/vetop.c
	$(CC) $(CFLAGS) -o $(OBJ)/vetop.o $(SRC)/vetop.c 

$(OBJ)/vet.o: $(HDRS) $(SRC)/vet.c
	$(CC) $(CFLAGS) -o $(OBJ)/vet.o $(SRC)/vet.c 

$(OBJ)/memlog.o: $(HDRS) $(SRC)/memlog.c
	$(CC) $(CFLAGS) -o $(OBJ)/memlog.o $(SRC)/memlog.c 
	
clean:
	rm -f $(EXE) $(OBJS) gmon.out
