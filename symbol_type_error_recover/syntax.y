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

typedef struct Function {
    char* name;
    char** param_types;
    int param_count;
    struct Function* next;
} Function;

Symbol* symbol_table = NULL;
Function* function_table = NULL;

int yylex(void);
void yyerror(const char *);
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
Function* add_function(char* name, char** param_types, int param_count);
Function* find_function(char* name);
void free_function_table(void);
char* get_param_type(char* param_name);

extern FILE *yyin, *yyout;
%}

%union{
  int i;
  float f;
  char c;
  char* s;
  struct {
      char** param_types;
      int param_count;
  } param_info;
}

%token <i> INT
%token <f> FLOAT
%token <c> CHAR
%token <s> STRING
%token <s> ID
%token DEF_INT DEF_FLOAT DEF_CHAR DEF_STRING DEF_VOID
%token EQ END LB RB LC RC COLON COMMA
%token CR

%type <param_info> paramlist typed_paramlist
%type <s> param typed_param
%type <s> func_decl

%define parse.error verbose

%%

program: line_list

line_list: line
         | line_list line
         | line_list error CR { 
              fprintf(stderr, "Error in line, recovered by skipping line\n");
          }
         ; 

line: sentence CR
    | CR
    ;
    

sentence: declaration 
        | functioncall
        ;

declaration: var_decl
           | func_decl

var_decl: DEF_INT ID END { 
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

func_decl: DEF_VOID ID LB typed_paramlist RB LC RC END {
    // 存储函数声明信息
    char** param_types = (char**)malloc(sizeof(char*) * $4.param_count);
    for (int i = 0; i < $4.param_count; i++) {
        param_types[i] = strdup($4.param_types[i]);
    }
    add_function($2, param_types, $4.param_count);
    fprintf(stderr, "Function '%s' declared with %d parameters\n", $2, $4.param_count);
}
        
functioncall: ID LB paramlist RB END { 
    Function* func = find_function($1);
    if (func != NULL) {
        // 检查参数数量匹配
        if ($3.param_count != func->param_count) {
            fprintf(stderr, "Error: Function '%s' expects %d parameters but got %d\n", 
                    $1, func->param_count, $3.param_count);
        } else {
            // 检查参数类型匹配
            int type_match = 1;
            for (int i = 0; i < func->param_count; i++) {
                if (strcmp($3.param_types[i], func->param_types[i]) != 0) {
                    fprintf(stderr, "Error: Parameter %d type mismatch in function '%s': expected '%s', got '%s'\n", 
                            i+1, $1, func->param_types[i], $3.param_types[i]);
                    type_match = 0;
                }
            }
            if (type_match) {
                fprintf(stderr, "Function call '%s' with %d parameters: type check passed\n", $1, func->param_count);
                generate_call($1);
            }
        }
    } else {
        fprintf(stderr, "Error: Undefined function '%s'\n", $1);
    }
    // 释放参数类型内存
    if ($3.param_types != NULL) {
        for (int i = 0; i < $3.param_count; i++) {
            free($3.param_types[i]);
        }
        free($3.param_types);
    }
}
| ID LB error RB END { 
    fprintf(stderr, "Error in function call '%s': recovered by skipping invalid parameters\n", $1);
    // 尝试生成调用，即使参数有错误
    generate_call($1);
}
| ID LB paramlist error END { 
    fprintf(stderr, "Missing closing parenthesis in function call '%s', recovered\n", $1);
    // 尝试生成调用，即使参数有错误
    generate_call($1);
}
| ID error paramlist RB END { 
    fprintf(stderr, "Missing opening parenthesis in function call '%s', recovered\n", $1);
    // 尝试生成调用，即使参数有错误
    generate_call($1);
}

typed_paramlist: typed_param { 
              $$.param_types = (char**)malloc(sizeof(char*));
              $$.param_types[0] = strdup($1);
              $$.param_count = 1;
          }
         | typed_paramlist COMMA typed_param { 
              $$.param_types = (char**)realloc($1.param_types, sizeof(char*) * ($1.param_count + 1));
              $$.param_types[$1.param_count] = strdup($3);
              $$.param_count = $1.param_count + 1;
          }
         | typed_paramlist COMMA error { 
              fprintf(stderr, "Error in parameter list, recovered by skipping\n");
              $$ = $1;
          }
         | typed_paramlist error { 
              fprintf(stderr, "Error in parameter list, recovered\n");
              $$ = $1;
          }
         | /* empty */ { 
              $$.param_types = NULL;
              $$.param_count = 0;
          }
         ;

typed_param: DEF_INT ID { $$ = strdup("int"); }
          | DEF_FLOAT ID { $$ = strdup("float"); }
          | DEF_CHAR ID { $$ = strdup("char"); }
          | DEF_STRING ID { $$ = strdup("string"); }
         ;

paramlist: param { 
              $$.param_types = (char**)malloc(sizeof(char*));
              $$.param_types[0] = strdup($1);
              $$.param_count = 1;
          }
         | paramlist COMMA param { 
              $$.param_types = (char**)realloc($1.param_types, sizeof(char*) * ($1.param_count + 1));
              $$.param_types[$1.param_count] = strdup($3);
              $$.param_count = $1.param_count + 1;
          }
         | paramlist COMMA error { 
              fprintf(stderr, "Error in parameter list, recovered by skipping\n");
              $$ = $1;
          }
         | paramlist error { 
              fprintf(stderr, "Error in parameter list, recovered\n");
              $$ = $1;
          }
         | /* empty */ { 
              $$.param_types = NULL;
              $$.param_count = 0;
          }
         ;

param: ID { 
          Symbol* sym = find_symbol($1);
          if (sym != NULL && sym->is_initialized) {
              generate_push_symbol(sym);
              $$ = strdup(sym->type);
          } else {
              fprintf(stderr, "Error: Undefined or uninitialized variable '%s'\n", $1);
              // 错误恢复：使用默认值
              if (sym != NULL) {
                  fprintf(stderr, "Recovery: Using default value for '%s'\n", $1);
                  generate_push_symbol(sym);
                  $$ = strdup(sym->type);
              } else {
                  fprintf(stderr, "Recovery: Pushing default value 0\n");
                  generate_ipush(0);
                  $$ = strdup("int"); // 默认类型
              }
          }
      }
     | INT { generate_ipush($1); $$ = strdup("int"); }
     | FLOAT { generate_fpush($1); $$ = strdup("float"); }
     | CHAR { generate_cpush($1); $$ = strdup("char"); }
     | STRING { generate_spush($1); $$ = strdup("string"); }
     | error { 
          fprintf(stderr, "Error in parameter, recovered by skipping\n");
          // 错误恢复：跳过错误的参数
          generate_ipush(0);
          $$ = strdup("int");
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

Function* add_function(char* name, char** param_types, int param_count) {
    Function* new_function = (Function*)malloc(sizeof(Function));
    new_function->name = strdup(name);
    new_function->param_types = (char**)malloc(sizeof(char*) * param_count);
    for (int i = 0; i < param_count; i++) {
        new_function->param_types[i] = strdup(param_types[i]);
    }
    new_function->param_count = param_count;
    new_function->next = function_table;
    function_table = new_function;
    return new_function;
}

Function* find_function(char* name) {
    Function* current = function_table;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void free_function_table(void) {
    Function* current = function_table;
    while (current != NULL) {
        Function* next = current->next;
        free(current->name);
        for (int i = 0; i < current->param_count; i++) {
            free(current->param_types[i]);
        }
        free(current->param_types);
        free(current);
        current = next;
    }
    function_table = NULL;
}

void generate_call(char* fname) {
    fprintf(yyout, "call %s\n", fname);
}

void generate_ipush(int i) {
    fprintf(yyout, "    push %d\n", i);
}

void generate_fpush(float f) {
    fprintf(yyout, "    push %f\n", f);
}

void generate_cpush(char c) {
    fprintf(yyout, "    push '%c'\n", c);
}

void generate_spush(char* s) {
    fprintf(yyout, "    push \"%s\"\n", s);
}

void generate_push_symbol(Symbol* sym) {
    if (strcmp(sym->type, "int") == 0) {
        fprintf(yyout, "    push %s\n", sym->name);
    } else if (strcmp(sym->type, "float") == 0) {
        fprintf(yyout, "    push %s\n", sym->name);
    } else if (strcmp(sym->type, "char") == 0) {
        fprintf(yyout, "    push %s\n", sym->name);
    } else if (strcmp(sym->type, "string") == 0) {
        fprintf(yyout, "    push %s\n", sym->name);
    }
}

void yyerror(const char *s) {
    fprintf(stderr, "error: %s\n", s);
}

int yywrap() {
    free_symbol_table();
    free_function_table();
    return 1;
}

int main(int argc, char **argv) {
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
    free_function_table();
    
    if (yyin != stdin) fclose(yyin);
    if (yyout != stdout) fclose(yyout);
    
    return 0;
}