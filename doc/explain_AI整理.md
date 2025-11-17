# Lex与Yacc/Flex与Bison入门教程

## 运行方法

在Linux环境（WSL）下运行OUT可执行文件：

```bash
./OUT ../txt/1/in.txt ../txt/1/out.txt
./OUT ../txt/2/in.txt ../txt/2/out.txt
```

## 基本目标

**源代码：**
```c
// 参数类型和实际值类型匹配
int a=3;
float f=1.11;
string s="hello";
char c='w';
// 参数传递
repeat(a,f,s,c,4,3.33,"world",'w');
```

**生成中间代码：**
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

## 代码结构

- **词法分析器 lex.l** - 识别token
- **语法分析器 syntax.y** - 匹配生成式，通过语义动作实现语法制导翻译

示例语义动作：
```c
declaration: DEF_INT ID END { 
    add_symbol($2, "int");
}
```

---

# 词法分析器 lex.l 详解

## 第一部分：正则定义

```c
ALPHA [a-zA-Z]
ID {ALPHA}+[a-zA-Z0-9_]*

INT 0|[1-9][0-9]*
FRAC \.[0-9]+
FLOAT {INT}{FRAC}
CHAR \'[^']\'
STRING \"[^"]*\"
```

## 第二部分：正则规则

```c
%%
"int"           return DEF_INT;
"float"         return DEF_FLOAT;
"char"          return DEF_CHAR;
"string"        return DEF_STRING;

{ID}            yylval.s = strdup(yytext); return ID;

{INT}           sscanf(yytext,"%i",&yylval.i); return INT;
{FLOAT}         sscanf(yytext,"%f",&yylval.f); return FLOAT;
{CHAR}          yylval.c = yytext[1]; return CHAR;           // 跳过单引号，取第二个字符
{STRING}        yylval.s = strdup(yytext+1); 
                yylval.s[strlen(yylval.s)-1] = '\0'; 
                return STRING;                              // 去掉双引号

"="             return EQ;
";"             return END;
"("             return LB;
")"             return RB;
","             return COMMA;
":"             return COLON;
"\n"            return CR;
```

## 关键概念解析

### 1. yylval的作用

**目的：** 在词法分析和语法分析之间传递token的实际值。

**示例：** 对于语句 `sum(a);`，词法分析器需要将函数名"sum"传递给语法分析器。

**实现方式：** 词法分析器将值存入yylval，语法分析器通过`$1`、`$2`等访问。

### 2. yylval的数据类型

在语法分析器中定义为union类型：

```c
%union{
  int i;
  float f;
  char c;
  char* s;
}
```

**为什么用union？** 因为语法分析器在压栈时不知道具体值的类型（可能是int、string等），union类型可以满足不同数据类型的存储需求。

### 3. 值传递的两种方式

**立即数传递（通过yylval）：**
```c
push 4          // yylval实现的
push 3.330000   // yylval实现的  
push "world"    // yylval实现的
```

**变量传递（通过符号表）：**
```c
push 3          // 符号表实现的
push 1.110000   // 符号表实现的
push "hello"    // 符号表实现的
```

### 4. 类型声明

语法分析器中需要声明token的类型：

```c
// syntax.y定义部分
%union{
  int i;
  float f;
  char c;
  char* s;
}
%token <i> INT      // INT终结符的值是int类型
%token <f> FLOAT    // FLOAT终结符的值是float类型  
%token <c> CHAR     // CHAR终结符的值是char类型
%token <s> STRING   // STRING终结符的值是char*类型
%token <s> ID       // ID终结符的值是char*类型
```

这样语法分析器就知道从栈中取出什么类型的值。

---

# 语法分析器 syntax.y 详解

## 第一部分：定义段

包含函数声明、符号表定义、yylval定义和终结符声明。

## 第二部分：规则段

### 1. 函数调用生成

```c
functioncall: ID LB paramlist RB END { generate_call($1); }

void generate_call(char* fname){
    fprintf(yyout, "call %s\n", fname);
}
```

### 2. 参数压栈生成

```c
param: ID { generate_spush($1); }
     | INT { generate_ipush($1); }
     | FLOAT { generate_fpush($1); }
     | CHAR { generate_cpush($1); }
     | STRING { generate_spush($1); }

void generate_ipush(int i){
    fprintf(yyout, "push %d\n", i);
}

void generate_fpush(float f){
    fprintf(yyout, "push %f\n", f);
}

void generate_cpush(char c){
    fprintf(yyout, "push %c\n", c);
}

void generate_spush(char* s){
    fprintf(yyout, "push %s\n", s);
}
```

## 第三部分：用户代码段

包含生成中间代码的自定义函数和main函数，main函数负责处理输入输出文件。

---

# 学习建议

## 入门路径

1. **先理解无符号表版本** - 查看仓库中的`no_symbol`文件夹
2. **掌握基础概念** - yylval、token类型、语义动作
3. **逐步深入** - 学习符号表的实现

## 推荐资料

[手把手教程-lex与yacc/flex与bison入门（一）](https://blog.csdn.net/weixin_44007632/article/details/108666375) - 1小时可学完

## 扩展功能

可添加的错误处理：
- 未初始化变量检查
- 类型不匹配错误
- 未声明变量使用

---

**总结：** 这个编译器通过词法分析识别token，语法分析匹配语言结构，语法制导翻译生成中间代码，实现了从高级语言到简单中间代码的转换。