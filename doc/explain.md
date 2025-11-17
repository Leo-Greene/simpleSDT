推荐资料（一个小时左右可以学完）：[手把手教程-lex与yacc/flex与bison入门（一）（使用windows环境）-CSDN博客](https://blog.csdn.net/weixin_44007632/article/details/108666375)

explain.md还有一个ai整理的版本，如果觉得我说的太乱也许可以看那个

# 运行方法

在linux环境（我用的wsl）下运行OUT可执行文件

```
(base) ┌──(admin㉿LAPTOP-TGHMFOIU)-[/mnt/d/Coding/Learning/Compiler/SDT/SimpleSDT/temp] 
└─$ ./OUT ../txt/1/in.txt ../txt/1/out.txt

(base) ┌──(admin㉿LAPTOP-TGHMFOIU)-[/mnt/d/Coding/Learning/Compiler/SDT/SimpleSDT/temp] 
└─$ ./OUT ../txt/2/in.txt ../txt/2/out.txt
```

# 基本目标

源代码

```c
// 参数类型和实际值类型匹配
int a=3;
float f=1.11;
string s="hello";
char c='w';
// 参数传递
repeat(a,f,s,c,4,3.33,"world",'w');
```

生成中间代码

```basic
push 3
push 1.110000
push "hello"
push 'w'
push 4
push 3.330000
push "world"
push 'w'
call repeat
```

# 代码基本结构

词法分析器lex.l+语法分析器syntax.y。词法分析器实现识别token，语法分析器负责匹配生成式，语法制导翻译通过语法分析器的语义动作实现，如 

```c
declaration: DEF_INT ID END { 
                add_symbol($2, "int");
            }
```

# 词法分析器lex.l

## 第一部分：正则定义（略）

```c
ALPHA [a-zA-Z]
ID {ALPHA}+[a-zA-Z0-9_]*

INT 0|[1-9][0-9]*
FRAC \.[0-9]+
FLOAT {INT}{FRAC}
CHAR \'[^']\'
STRING \"[^"]*\"
```

## 第二部分：正则表达式（重点）

```c
%%
"int"		   return DEF_INT;
"float"	       return DEF_FLOAT;
"char"		   return DEF_CHAR;
"string"       return DEF_STRING;

{ID}           yylval.s = strdup(yytext); return ID;

{INT}          sscanf(yytext,"%i",&yylval.i); return INT;
{FLOAT}        sscanf(yytext,"%f",&yylval.f); return FLOAT;
{CHAR}         yylval.c = yytext[1]; return CHAR;  // 跳过单引号，取第二个字符
{STRING}       yylval.s = strdup(yytext+1); yylval.s[strlen(yylval.s)-1] = '\0'; return STRING;  // 去掉双引号

"="			   return EQ;

";"			   return END;
"("			   return LB;
")"			   return RB;
","			   return COMMA;
":"			   return COLON;

"\n"		   return CR;
```

### 注意点一：返回值的时候除了return之外还给yylval赋值的意义（这部分可以在推荐资料中学到，比我讲的清楚）

1. yylval的使用目的：语法分析的时候有这样的语句`functioncall: ID LB paramlist RB END { generate_call($1); }` ，$1就是ID的值（在实际例子中，可能是`sum(a);` 中的”sum”），但是语法分析器也许不会知道实际值是”sum”，这时就需要词法分析器传递这个值，传递的方式就是传到yylval中。（PS：细节可能还包括语法分析的时候会把yylval压入数值栈，对应的语义符号同步压入符号栈，在数值栈就可以找到想找的语义符号的实际值，但是我觉得不理解这个也没影响，而且我也没实证这说的对不对，就是大概感觉挺合理的）
2. yylval的数据结构定义在语法分析器中，是union类型 
    
    ```c
    %union{
      int i;
      float f;
      char c;
      char* s;
    }
    ```
    
    关于为什么要给yylval定义为union类型，可能是压栈的时候语法分析器不知道具体数值的类型，也许是int，也许是string，但是同样的都是压yylval这个对象，所以定义成union类型，满足不同需要
    
3. yylval最后实现的主要是打印函数名称以及立即数，而函数调用中传参的另一种方式是变量传参，这个主要通过符号表实现（符号表我也没仔细看，所以可能要自己理解）
    
    ```c
    //输入
    int a=3;
    float f=1.11;
    string s="hello";
    char c='w';
    repeat(a,f,s,c,4,3.33,"world",'w');
    //输出
    push 3  //符号表实现的
    push 1.110000 //符号表实现的   
    push "hello" //符号表实现的
    push 'w' //符号表实现的
    push 4   //yylval实现的
    push 3.330000   //yylval实现的
    push "world"   //yylval实现的
    push 'w'   //yylval实现的
    call repeat   //yylval实现的
    ```
    
4. $1可能就是从数值栈中取值，词法分析器已经给yylval赋值了，但是也许语法分析器还不知道从栈中取出的是什么类型的数值，所以定义部分需要加这几个函数类型声明，告诉语法分析器该取出数值的类型，如`%token <i> INT`中的i表示INT终结符的数值是int类型（类型定义在yylval的union结构体中）
    
    ```c
    // syntax.y的定义部分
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
    
    // syntax.y的规则部分截取
    param: INT { generate_ipush($1); }
         | FLOAT { generate_fpush($1); }
         | CHAR { generate_cpush($1); }
         | STRING { generate_spush($1); }
    
    ```
    

## 第三部分：C代码（无）

# 语法分析器syntax.y

如果不想看符号表定义的话，可以先在仓库的no_symbol文件夹里面看没有符号表的简单版本，当然功能也不完整，这里我也没懂符号表，所以先对no_symbol里面的版本讲解

## 第一部分：定义

主要就是函数声明、符号表、yylval定义还有终结符声明，词法分析器讲过了，这里就略过

## 第二部分：产生式

主要看语法制导翻译部分（call语句生成和push语句生成）

1. call语句生成 
    
    ```c
    functioncall: ID LB paramlist RB END {generate_call($1);}
    
    void generate_call(char* fname){
        fprintf(yyout,"call %s\n", fname);
    }
    ```
    
2. push语句生成
    
    ```c
    param: ID {generate_spush($1);}
       | INT {generate_ipush($1);}
       | FLOAT {generate_fpush($1);}
       | CHAR {generate_cpush($1);}
       | STRING {generate_spush($1);}
       
       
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
    ```
    

## 第三部分：C代码

主要包含了生成中间代码的自定义函数（generate_xxx）和main函数，main函数主要确定了输入输出文件

# 可以添加的部分

1. 错误处理，比如没有给变量赋初值就传给函数

---

END