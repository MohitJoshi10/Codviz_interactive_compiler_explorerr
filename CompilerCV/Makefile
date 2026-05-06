CC=gcc
FLEX=flex
BISON=bison
CFLAGS=-Wall -g
OBJS=main.o ast.o symtab.o globals.o codegen.o interpreter.o parser.tab.o lex.yy.o

all: compiler

compiler: $(OBJS)
	$(CC) $(CFLAGS) -o compiler $(OBJS)

parser.tab.c parser.tab.h: parser.y
	$(BISON) -d parser.y

lex.yy.c: lexer.l parser.tab.h
	$(FLEX) lexer.l

main.o: main.c globals.h ast.h symtab.h interpreter.h
ast.o: ast.c ast.h
symtab.o: symtab.c symtab.h
globals.o: globals.c globals.h symtab.h ast.h
codegen.o: codegen.c codegen.h ast.h
interpreter.o: interpreter.c interpreter.h
parser.tab.o: parser.tab.c ast.h symtab.h globals.h codegen.h interpreter.h
lex.yy.o: lex.yy.c parser.tab.h

clean:
	rm -f *.o lex.yy.c parser.tab.c parser.tab.h compiler 