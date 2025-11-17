%{
    #include "lex.yy.c"
    void yyerror(const char*);
%}

%nonassoc LOWER_RB LOWER_COMMA  
%nonassoc RB COMMA 
%token LC RC LB COLON
%token STRING NUMBER WRONGINT
%token TRUE FALSE VNULL

   

%%

Json:
    Value
    ;

Value:
    Object
    | Array %prec LOWER_COMMA
    | STRING
    | NUMBER
    | TRUE
    | FALSE
    | VNULL
    | Array COMMA %prec LOWER_RB error { puts("Comma after the close, recovered"); }
    ;

Object:
    LC RC
    | LC Members RC
    | LC Members RC Value error { puts("Extra value after close, recovered"); }
    | LC Members COMMA error { puts("Comma instead if closing brace, recovered"); }
    ;

// 逗号隔开
Members:
    Member %prec LOWER_COMMA
    | Member COMMA Members
    | Member COMMA COMMA Members { puts("extra comma, recovered"); }
    ;

// ：隔开
Member:
    STRING COLON Value %prec LOWER_COMMA
    | STRING COLON Value COMMA error  { puts("Extra comma, recovered"); }
    | STRING COLON WRONGINT error { puts("Numbers cannot have leading zeroes, recovered"); }
    | STRING Value error { puts("Missing colon, recovered"); }
    | STRING COLON COLON Value error { puts("Double colon, recovered"); }
    | STRING COMMA Value error { puts("Comma instead of colon, recovered"); }
    ;

Array:
    LB RB
    | LB Values RB %prec LOWER_RB
    | LB Values RC error { puts("unmatched right bracket, recovered"); }
    | LB Values error { puts("Unclosed array, recovered"); }
    | LB Values RB RB error { puts("Extra close, recovered"); }
    ;

Values:
    Value
    | Value COMMA Values
    | Value COMMA error { puts("extra comma, recovered"); }
    | Value COMMA COMMA error { puts("double extra comma, recovered"); }
    | COMMA Values error { puts("<-- missing value, recovered"); }
    | Value COLON Values error { puts("Colon instead of comma, recovered"); }
    ;

%%

void yyerror(const char *s) {
    printf("syntax error: ");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
        exit(-1);
    } else if (!(yyin = fopen(argv[1], "r"))) {
        perror(argv[1]);
        exit(-1);
    }
    yyparse();
    return 0;
}