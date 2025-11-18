%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Symbol {
    char* name;
    char* type;
    union {
        int int_val;
        float float_val;
        char char_val;
        char* string_val;
    } value;
    int is_initialized;
    struct Symbol* next;
} Symbol;

Symbol* symbol_table = NULL;

int yylex(void);
void yyerror(char *);
void generate_call(char* fname);
void generate_ipush(int i);
void generate_fpush(float f);
void generate_cpush(char c);
void generate_spush(char* s);
Symbol* add_symbol(char* name, char* type);
void set_symbol_value(Symbol* sym, void* value);
void generate_push_symbol(Symbol* sym);
Symbol* find_symbol(char* name);
void free_symbol_table(void);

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

%error-verbose

%%

program: line_list

line_list: line
         | line_list line
         | line_list error CR { 
              fprintf(stderr, "Error in line, recovered by skipping line\n");
          }
         ; 

line: sentence CR

sentence: declaration 
        | functioncall
        ;

declaration: DEF_INT ID END { 
                add_symbol($2, "int");
            }
           | DEF_FLOAT ID END { 
                add_symbol($2, "float");
            }
           | DEF_CHAR ID END { 
                add_symbol($2, "char");
            }
           | DEF_STRING ID END { 
                add_symbol($2, "string");
            }
           | DEF_INT ID EQ INT END { 
                Symbol* sym = add_symbol($2, "int");
                set_symbol_value(sym, &$4);
            }
           | DEF_INT ID EQ CHAR END { 
                Symbol* sym = add_symbol($2, "int");
                int value = (int)$4;
                set_symbol_value(sym, &value);
            }
           | DEF_FLOAT ID EQ FLOAT END { 
                Symbol* sym = add_symbol($2, "float");
                set_symbol_value(sym, &$4);
            }
           | DEF_FLOAT ID EQ INT END { 
                Symbol* sym = add_symbol($2, "float");
                float value = (float)$4;
                set_symbol_value(sym, &value);
            }
           | DEF_CHAR ID EQ CHAR END { 
                Symbol* sym = add_symbol($2, "char");
                set_symbol_value(sym, &$4);
            }
           | DEF_CHAR ID EQ INT END { 
                Symbol* sym = add_symbol($2, "char");
                char value = (char)$4;
                set_symbol_value(sym, &value);
            }
           | DEF_STRING ID EQ STRING END { 
                Symbol* sym = add_symbol($2, "string");
                set_symbol_value(sym, $4);
            }
           | DEF_INT ID error END { 
                fprintf(stderr, "Error in int declaration, recovered\n");
                add_symbol($2, "int");
            }
           | DEF_FLOAT ID error END { 
                fprintf(stderr, "Error in float declaration, recovered\n");
                add_symbol($2, "float");
            }
           | DEF_CHAR ID error END { 
                fprintf(stderr, "Error in char declaration, recovered\n");
                add_symbol($2, "char");
            }
           | DEF_STRING ID error END { 
                fprintf(stderr, "Error in string declaration, recovered\n");
                add_symbol($2, "string");
            }
        
functioncall: ID LB paramlist RB END { generate_call($1); }
         | ID LB error RB END { 
              fprintf(stderr, "Error in function call parameters, recovered\n");
              generate_call($1);
          }
         | ID LB paramlist error END { 
              fprintf(stderr, "Missing closing parenthesis, recovered\n");
              generate_call($1);
          }
         | ID error paramlist RB END { 
              fprintf(stderr, "Missing opening parenthesis, recovered\n");
              generate_call($1);
          }

paramlist: param 
         | paramlist COMMA param
         | paramlist COMMA error { 
              fprintf(stderr, "Error in parameter list, recovered by skipping\n");
          }
         | paramlist error { 
              fprintf(stderr, "Error in parameter list, recovered\n");
          }
         | /* empty */
         ;

param: ID { 
          Symbol* sym = find_symbol($1);
          if (sym != NULL && sym->is_initialized) {
              generate_push_symbol(sym);
          } else {
              fprintf(stderr, "Error: Undefined or uninitialized variable '%s'\n", $1);
              // 错误恢复：使用默认值
              if (sym != NULL) {
                  fprintf(stderr, "Recovery: Using default value for '%s'\n", $1);
                  generate_push_symbol(sym);
              } else {
                  fprintf(stderr, "Recovery: Pushing default value 0\n");
                  generate_ipush(0);
              }
          }
      }
     | INT { generate_ipush($1); }
     | FLOAT { generate_fpush($1); }
     | CHAR { generate_cpush($1); }
     | STRING { generate_spush($1); }
     | error { 
          fprintf(stderr, "Error in parameter, recovered by skipping\n");
          // 错误恢复：跳过错误的参数
      }

%%

Symbol* add_symbol(char* name, char* type) {
    Symbol* new_symbol = (Symbol*)malloc(sizeof(Symbol));
    new_symbol->name = strdup(name);
    new_symbol->type = strdup(type);
    new_symbol->is_initialized = 0;
    new_symbol->next = symbol_table;
    symbol_table = new_symbol;
    
    if (strcmp(type, "int") == 0) {
        new_symbol->value.int_val = 0;
    } else if (strcmp(type, "float") == 0) {
        new_symbol->value.float_val = 0.0;
    } else if (strcmp(type, "char") == 0) {
        new_symbol->value.char_val = '\0';
    } else if (strcmp(type, "string") == 0) {
        new_symbol->value.string_val = strdup("");
    }
    
    return new_symbol;
}

void set_symbol_value(Symbol* sym, void* value) {
    if (sym == NULL) return;
    
    sym->is_initialized = 1;
    
    if (strcmp(sym->type, "int") == 0) {
        sym->value.int_val = *(int*)value;
    } else if (strcmp(sym->type, "float") == 0) {
        sym->value.float_val = *(float*)value;
    } else if (strcmp(sym->type, "char") == 0) {
        sym->value.char_val = *(char*)value;
    } else if (strcmp(sym->type, "string") == 0) {
        if (sym->value.string_val != NULL) {
            free(sym->value.string_val);
        }
        sym->value.string_val = strdup((char*)value);
    }
}

Symbol* find_symbol(char* name) {
    Symbol* current = symbol_table;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void free_symbol_table(void) {
    Symbol* current = symbol_table;
    while (current != NULL) {
        Symbol* next = current->next;
        free(current->name);
        free(current->type);
        if (strcmp(current->type, "string") == 0 && current->value.string_val != NULL) {
            free(current->value.string_val);
        }
        free(current);
        current = next;
    }
    symbol_table = NULL;
}

void generate_push_symbol(Symbol* sym) {
    if (sym == NULL) return;
    
    if (!sym->is_initialized) {
        fprintf(stderr, "Warning: Using uninitialized variable '%s'\n", sym->name);
        return;
    }
    
    if (strcmp(sym->type, "int") == 0) {
        fprintf(yyout, "push %d\n", sym->value.int_val);
    } else if (strcmp(sym->type, "float") == 0) {
        fprintf(yyout, "push %f\n", sym->value.float_val);
    } else if (strcmp(sym->type, "char") == 0) {
        fprintf(yyout, "push '%c'\n", sym->value.char_val);
    } else if (strcmp(sym->type, "string") == 0) {
        fprintf(yyout, "push \"%s\"\n", sym->value.string_val);
    }
}

void generate_call(char* fname){
    fprintf(yyout, "call %s\n", fname);
}

void generate_ipush(int i){
    fprintf(yyout, "push %d\n", i);
}

void generate_fpush(float f){
    fprintf(yyout, "push %f\n", f);
}

void generate_cpush(char c){
    fprintf(yyout, "push '%c'\n", c);
}

void generate_spush(char* s){
    fprintf(yyout, "push \"%s\"\n", s);
}

void yyerror(char *str){
    extern int yylineno;
    fprintf(stderr, "Line %d: error: %s\n", yylineno, str);
}

int yywrap(){
    free_symbol_table();
    return 1;
}

int main(int argc, char **argv)
{
  if (argc > 1) {
    FILE *file = fopen(argv[1], "r");
    if (file) {
      yyin = file;
    }
  }
  
  if (argc > 2) {
    FILE *file = fopen(argv[2], "w");
    if (file) {
      yyout = file;
    }
  }
  
  yyparse();
  free_symbol_table();
  
  if (yyin != stdin) fclose(yyin);
  if (yyout != stdout) fclose(yyout);
  
  return 0;
}