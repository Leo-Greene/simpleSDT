CC=gcc
FLEX=flex
BISON=bison

.lex: lex.l
	$(FLEX) lex.l
.syntax: syntax.y
	$(BISON) --yacc -dv syntax.y
jp: .lex .syntax
	$(CC) -o OUT y.tab.c lex.yy.c
clean:
	@rm -f syntax.tab.c syntax.tab.h lex.yy.c *.out
