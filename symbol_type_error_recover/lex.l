%{
    #include <stdio.h>
    #include"y.tab.h"
    void yyerror(char *);
%}

ALPHA [a-zA-Z]
ID {ALPHA}+[a-zA-Z0-9_]*

INT 0|[1-9][0-9]*
FRAC \.[0-9]+
FLOAT {INT}{FRAC}
CHAR \'[^']\'
STRING \"[^"]*\"


%%
"int"		   return DEF_INT;
"float"	       return DEF_FLOAT;
"char"		   return DEF_CHAR;
"string"       return DEF_STRING;
"void"		   return DEF_VOID;

{ID}           yylval.s = strdup(yytext); return ID;

{INT}          sscanf(yytext,"%i",&yylval.i); return INT;
{FLOAT}        sscanf(yytext,"%f",&yylval.f); return FLOAT;
{CHAR}         yylval.c = yytext[1]; return CHAR;  // 跳过单引号，取第二个字符
{STRING}       yylval.s = strdup(yytext+1); yylval.s[strlen(yylval.s)-1] = '\0'; return STRING;  // 去掉双引号

"="			   return EQ;

";"			   return END;
"("			   return LB;
")"			   return RB;
"{"            return LC;
"}"            return RC;
","			   return COMMA;
":"			   return COLON;

"\n"		   return CR;



%%
