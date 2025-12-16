CC = gcc
LIBS = -lm
SRC = src
OBJ = obj
INC = include
BIN = bin
OBJS = $(OBJ)/matop.o $(OBJ)/mat.o $(OBJ)/memlog.o
HDRS = $(INC)/mat.h $(INC)/memlog.h $(INC)/msgassert.h
CFLAGS = -pg -Wall -c -I$(INC)
ANALISAMEM = ../analisamem/bin/analisamem

EXE = $(BIN)/matop

all:  mem perf gprof

mem: $(EXE)

	$(EXE) -c /tmp/m1.txt -x 5 -y 5 -p /tmp/somalog.out
	$(EXE) -c /tmp/m2.txt -x 5 -y 5 -p /tmp/somalog.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/rsoma5.txt -p /tmp/somalog.out -l 
	rm -rf /tmp/somadinmatriz
	mkdir /tmp/somadinmatriz
	$(ANALISAMEM) -i /tmp/somalog.out -p /tmp/somadinmatriz/somadinmatriz

	$(EXE) -c /tmp/m1.txt -x 5 -y 5 -p /tmp/multlog.out
	$(EXE) -c /tmp/m2.txt -x 5 -y 5 -p /tmp/multlog.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/rmult5.txt -p /tmp/multlog.out -l
	rm -rf /tmp/multdinmatriz
	mkdir /tmp/multdinmatriz
	$(ANALISAMEM) -i /tmp/multlog.out -p /tmp/multdinmatriz/multdinmatriz 

	$(EXE) -c /tmp/m1.txt -x 5 -y 5 -p /tmp/transplog.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/rtransp5.txt -p /tmp/transplog.out -l
	rm -rf /tmp/transpdinmatriz
	mkdir /tmp/transpdinmatriz
	$(ANALISAMEM) -i /tmp/transplog.out -p /tmp/transpdinmatriz/transpdinmatriz

perf: $(EXE)

	$(EXE) -c /tmp/m1.txt -x 10 -y 10 -p /tmp/somadinmatriz/soma10.out
	$(EXE) -c /tmp/m2.txt -x 10 -y 10 -p /tmp/somadinmatriz/soma10.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsoma10.txt -p /tmp/somadinmatriz/soma10.out
	$(EXE) -c /tmp/m1.txt -x 10 -y 10 -p /tmp/multdinmatriz/mult10.out
	$(EXE) -c /tmp/m2.txt -x 10 -y 10 -p /tmp/multdinmatriz/mult10.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmult10.txt -p /tmp/multdinmatriz/mult10.out  
	$(EXE) -c /tmp/m1.txt -x 10 -y 10 -p /tmp/transpdinmatriz/transp10.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtransp10.txt -p /tmp/transpdinmatriz/transp10.out 

	$(EXE) -c /tmp/m1.txt -x 20 -y 20 -p /tmp/somadinmatriz/soma20.out
	$(EXE) -c /tmp/m2.txt -x 20 -y 20 -p /tmp/somadinmatriz/soma20.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsoma20.txt -p /tmp/somadinmatriz/soma20.out  
	$(EXE) -c /tmp/m1.txt -x 20 -y 20 -p /tmp/multdinmatriz/mult20.out
	$(EXE) -c /tmp/m2.txt -x 20 -y 20 -p /tmp/multdinmatriz/mult20.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmult20.txt -p /tmp/multdinmatriz/mult20.out
	$(EXE) -c /tmp/m1.txt -x 20 -y 20 -p /tmp/transpdinmatriz/transp20.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtransp20.txt -p /tmp/transpdinmatriz/transp20.out

	$(EXE) -c /tmp/m1.txt -x 30 -y 30 -p /tmp/somadinmatriz/soma30.out
	$(EXE) -c /tmp/m2.txt -x 30 -y 30 -p /tmp/somadinmatriz/soma30.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsoma30.txt -p /tmp/somadinmatriz/soma30.out
	$(EXE) -c /tmp/m1.txt -x 30 -y 30 -p /tmp/multdinmatriz/mult30.out
	$(EXE) -c /tmp/m2.txt -x 30 -y 30 -p /tmp/multdinmatriz/mult30.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmult30.txt -p /tmp/multdinmatriz/mult30.out 
	$(EXE) -c /tmp/m1.txt -x 30 -y 30 -p /tmp/transpdinmatriz/transp30.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtransp30.txt -p /tmp/transpdinmatriz/transp30.out

	$(EXE) -c /tmp/m1.txt -x 40 -y 40 -p /tmp/somadinmatriz/soma40.out
	$(EXE) -c /tmp/m2.txt -x 40 -y 40 -p /tmp/somadinmatriz/soma40.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsoma40.txt -p /tmp/somadinmatriz/soma40.out
	$(EXE) -c /tmp/m1.txt -x 40 -y 40 -p /tmp/multdinmatriz/mult40.out
	$(EXE) -c /tmp/m2.txt -x 40 -y 40 -p /tmp/multdinmatriz/mult40.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmult40.txt -p /tmp/multdinmatriz/mult40.out 
	$(EXE) -c /tmp/m1.txt -x 40 -y 40 -p /tmp/transpdinmatriz/transp40.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtransp40.txt -p /tmp/transpdinmatriz/transp40.out

	$(EXE) -c /tmp/m1.txt -x 50 -y 50 -p /tmp/somadinmatriz/soma50.out
	$(EXE) -c /tmp/m2.txt -x 50 -y 50 -p /tmp/somadinmatriz/soma50.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsoma50.txt -p /tmp/somadinmatriz/soma50.out
	$(EXE) -c /tmp/m1.txt -x 50 -y 50 -p /tmp/multdinmatriz/mult50.out
	$(EXE) -c /tmp/m2.txt -x 50 -y 50 -p /tmp/multdinmatriz/mult50.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmult50.txt -p /tmp/multdinmatriz/mult50.out
	$(EXE) -c /tmp/m1.txt -x 50 -y 50 -p /tmp/transpdinmatriz/transp50.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtransp50.txt -p /tmp/transpdinmatriz/transp50.out

gprof: $(BIN)/matop

	$(EXE) -c /tmp/m1.txt -x 1000 -y 1000 -p /tmp/somadinmatriz/soma1000gprof.out
	$(EXE) -c /tmp/m2.txt -x 1000 -y 1000 -p /tmp/somadinmatriz/soma1000gprof.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsomag1000.txt -p /tmp/somadinmatriz/soma1000gprof.out
	gprof $(EXE) gmon.out > /tmp/somadinmatriz/soma1000gprof.txt
	$(EXE) -c /tmp/m1.txt -x 1000 -y 1000 -p /tmp/multdinmatriz/mult1000gprof.out
	$(EXE) -c /tmp/m2.txt -x 1000 -y 1000 -p /tmp/multdinmatriz/mult1000gprof.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmultg1000.txt -p /tmp/multdinmatriz/mult1000gprof.out 
	gprof $(EXE) gmon.out > /tmp/multdinmatriz/mult1000gprof.txt
	$(EXE) -c /tmp/m1.txt -x 1000 -y 1000 -p /tmp/transpdinmatriz/transp1000gprof.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtranspg1000.txt -p /tmp/transpdinmatriz/transp1000gprof.out
	gprof $(EXE) gmon.out > /tmp/transpdinmatriz/transp1000gprof.txt

	$(EXE) -c /tmp/m1.txt -x 1500 -y 1500 -p /tmp/somadinmatriz/soma1500gprof.out
	$(EXE) -c /tmp/m2.txt -x 1500 -y 1500 -p /tmp/somadinmatriz/soma1500gprof.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsomag1500.txt -p /tmp/somadinmatriz/soma1500gprof.out
	gprof $(EXE) gmon.out > /tmp/somadinmatriz/soma1500gprof.txt
	$(EXE) -c /tmp/m1.txt -x 1500 -y 1500 -p /tmp/multdinmatriz/mult1500gprof.out
	$(EXE) -c /tmp/m2.txt -x 1500 -y 1500 -p /tmp/multdinmatriz/mult1500gprof.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmultg1500.txt -p /tmp/multdinmatriz/mult1500gprof.out 
	gprof $(EXE) gmon.out > /tmp/multdinmatriz/mult1500gprof.txt
	$(EXE) -c /tmp/m1.txt -x 1500 -y 1500 -p /tmp/transpdinmatriz/transp1500gprof.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtranspg1500.txt -p /tmp/transpdinmatriz/transp1500gprof.out
	gprof $(EXE) gmon.out > /tmp/transpdinmatriz/transp1500gprof.txt

	$(EXE) -c /tmp/m1.txt -x 2000 -y 2000 -p /tmp/somadinmatriz/soma2000gprof.out
	$(EXE) -c /tmp/m2.txt -x 2000 -y 2000 -p /tmp/somadinmatriz/soma2000gprof.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsomag2000.txt -p /tmp/somadinmatriz/soma2000gprof.out
	gprof $(EXE) gmon.out > /tmp/somadinmatriz/soma2000gprof.txt
	$(EXE) -c /tmp/m1.txt -x 2000 -y 2000 -p /tmp/multdinmatriz/mult2000gprof.out
	$(EXE) -c /tmp/m2.txt -x 2000 -y 2000 -p /tmp/multdinmatriz/mult2000gprof.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmultg2000.txt -p /tmp/multdinmatriz/mult2000gprof.out
	gprof $(EXE) gmon.out > /tmp/multdinmatriz/mult2000gprof.txt
	$(EXE) -c /tmp/m1.txt -x 2000 -y 2000 -p /tmp/transpdinmatriz/transp2000gprof.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtranspg2000.txt -p /tmp/transpdinmatriz/transp2000gprof.out
	gprof $(EXE) gmon.out > /tmp/transpdinmatriz/transp2000gprof.txt

	$(EXE) -c /tmp/m1.txt -x 2500 -y 2500 -p /tmp/somadinmatriz/soma2500gprof.out
	$(EXE) -c /tmp/m2.txt -x 2500 -y 2500 -p /tmp/somadinmatriz/soma2500gprof.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsomag2500.txt -p /tmp/somadinmatriz/soma2500gprof.out
	gprof $(EXE) gmon.out > /tmp/somadinmatriz/soma2500gprof.txt
	$(EXE) -c /tmp/m1.txt -x 2500 -y 2500 -p /tmp/multdinmatriz/mult2500gprof.out
	$(EXE) -c /tmp/m2.txt -x 2500 -y 2500 -p /tmp/multdinmatriz/mult2500gprof.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmultg2500.txt -p /tmp/multdinmatriz/mult2500gprof.out
	gprof $(EXE) gmon.out > /tmp/multdinmatriz/mult2500gprof.txt
	$(EXE) -c /tmp/m1.txt -x 2500 -y 2500 -p /tmp/transpdinmatriz/transp2500gprof.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtranspg2500.txt -p /tmp/transpdinmatriz/transp2500gprof.out
	gprof $(EXE) gmon.out > /tmp/transpdinmatriz/transp2500gprof.txt

	$(EXE) -c /tmp/m1.txt -x 3000 -y 3000 -p /tmp/somadinmatriz/soma3000gprof.out
	$(EXE) -c /tmp/m2.txt -x 3000 -y 3000 -p /tmp/somadinmatriz/soma3000gprof.out
	$(EXE) -s -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/somadinmatriz/rsomag3000.tx -p /tmp/somadinmatriz/soma3000gprof.out
	gprof $(EXE) gmon.out > /tmp/somadinmatriz/soma3000gprof.txt
	$(EXE) -c /tmp/m1.txt -x 3000 -y 3000 -p /tmp/multdinmatriz/mult3000gprof.out
	$(EXE) -c /tmp/m2.txt -x 3000 -y 3000 -p /tmp/multdinmatriz/mult3000gprof.out
	$(EXE) -m -1 /tmp/m1.txt -2 /tmp/m2.txt -o /tmp/multdinmatriz/rmultg3000.txt -p /tmp/multdinmatriz/mult3000gprof.out
	gprof $(EXE) gmon.out > /tmp/multdinmatriz/mult3000gprof.txt
	$(EXE) -c /tmp/m1.txt -x 3000 -y 3000 -p /tmp/transpdinmatriz/transp3000gprof.out
	$(EXE) -t -1 /tmp/m1.txt -o /tmp/transpdinmatriz/rtranspg3000.txt -p /tmp/transpdinmatriz/transp3000gprof.out
	gprof $(EXE) gmon.out > /tmp/transpdinmatriz/transp3000gprof.txt

$(BIN)/matop: $(OBJS)
	$(CC) -pg -o $(BIN)/matop $(OBJS) $(LIBS)

$(OBJ)/matop.o: $(HDRS) $(SRC)/matop.c
	$(CC) $(CFLAGS) -o $(OBJ)/matop.o $(SRC)/matop.c 

$(OBJ)/mat.o: $(HDRS) $(SRC)/mat.c
	$(CC) $(CFLAGS) -o $(OBJ)/mat.o $(SRC)/mat.c 

$(OBJ)/memlog.o: $(HDRS) $(SRC)/memlog.c
	$(CC) $(CFLAGS) -o $(OBJ)/memlog.o $(SRC)/memlog.c 
	
clean:
	rm -f $(EXE) $(OBJS) gmon.out
