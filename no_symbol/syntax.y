%{
#include <stdio.h>
#include <string.h>
int yylex(void);
void yyerror(char *);
void generate_call(char* fname);
void generate_ipush(int i);
void generate_fpush(float f);
void generate_cpush(char c);
void generate_spush(char* s);
extern FILE *yyin, *yyout;
%}

%union{
  int i;
  float f;
  char c;
  char* s;
}
%token <i> INT
%token <f> FLOAT
%token <c> CHAR
%token <s> STRING
%token <s> ID
%token DEF_INT DEF_FLOAT DEF_CHAR DEF_STRING
%token EQ END LB RB COLON COMMA
%token CR

%%
        program: line_list

        line_list: line
                 | line_list line
                 ; 

        line: sentence CR

        sentence: declaration 
                | functioncall
                ;

        declaration: DEF_INT ID END 
                   | DEF_FLOAT ID END
                   | DEF_CHAR ID END
                   | DEF_INT ID EQ INT END {$2=$4;}
                   | DEF_INT ID EQ CHAR END {$2=$4;}
                   | DEF_FLOAT ID EQ FLOAT END {$2=$4;}
                   | DEF_FLOAT ID EQ INT END {$2=$4;}
                   | DEF_CHAR ID EQ CHAR END {$2=$4;}
                   | DEF_CHAR ID EQ INT END {$2=$4;}
                   | DEF_STRING ID EQ STRING END {$2=$4;}
        
        functioncall: ID LB paramlist RB END {generate_call($1);}

        paramlist: param 
                 | paramlist COMMA param

        param: ID {generate_spush($1);}
             | INT {generate_ipush($1);}
             | FLOAT {generate_fpush($1);}
             | CHAR {generate_cpush($1);}
             | STRING {generate_spush($1);}


%%
void generate_call(char* fname){
    fprintf(yyout,"call %s\n", fname);
}

void generate_ipush(int i){
    fprintf(yyout,"push %d\n", i);
}

void generate_fpush(float f){
    fprintf(yyout,"push %f\n", f);
}

void generate_cpush(char c){
    fprintf(yyout,"push %c\n", c);
}

void generate_spush(char* s){
    fprintf(yyout,"push %s\n", s);
}

void yyerror(char *str){
    fprintf(stderr,"error:%s\n",str);
}

int yywrap(){
    return 1;
}

int main(int argc, char **argv)
{
  if (argc>1)
  {
    FILE *file;
	file=fopen(argv[1],"r");
	if(file)
	  yyin=file;
  }
  if (argc>2)
  {
	FILE *file;
	file=fopen(argv[2],"w");
	if(file)
	{
	  yyout=file;
	  //freopen(argv[2],"w",stdout);
	 }
  }
  
  yyparse();
}
