/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "syntax.y"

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

#line 119 "y.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    INT = 258,                     /* INT  */
    FLOAT = 259,                   /* FLOAT  */
    CHAR = 260,                    /* CHAR  */
    STRING = 261,                  /* STRING  */
    ID = 262,                      /* ID  */
    DEF_INT = 263,                 /* DEF_INT  */
    DEF_FLOAT = 264,               /* DEF_FLOAT  */
    DEF_CHAR = 265,                /* DEF_CHAR  */
    DEF_STRING = 266,              /* DEF_STRING  */
    DEF_VOID = 267,                /* DEF_VOID  */
    EQ = 268,                      /* EQ  */
    END = 269,                     /* END  */
    LB = 270,                      /* LB  */
    RB = 271,                      /* RB  */
    LC = 272,                      /* LC  */
    RC = 273,                      /* RC  */
    COLON = 274,                   /* COLON  */
    COMMA = 275,                   /* COMMA  */
    CR = 276                       /* CR  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define INT 258
#define FLOAT 259
#define CHAR 260
#define STRING 261
#define ID 262
#define DEF_INT 263
#define DEF_FLOAT 264
#define DEF_CHAR 265
#define DEF_STRING 266
#define DEF_VOID 267
#define EQ 268
#define END 269
#define LB 270
#define RB 271
#define LC 272
#define RC 273
#define COLON 274
#define COMMA 275
#define CR 276

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 49 "syntax.y"

  int i;
  float f;
  char c;
  char* s;
  struct {
      char** param_types;
      int param_count;
  } param_info;

#line 225 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT = 3,                        /* INT  */
  YYSYMBOL_FLOAT = 4,                      /* FLOAT  */
  YYSYMBOL_CHAR = 5,                       /* CHAR  */
  YYSYMBOL_STRING = 6,                     /* STRING  */
  YYSYMBOL_ID = 7,                         /* ID  */
  YYSYMBOL_DEF_INT = 8,                    /* DEF_INT  */
  YYSYMBOL_DEF_FLOAT = 9,                  /* DEF_FLOAT  */
  YYSYMBOL_DEF_CHAR = 10,                  /* DEF_CHAR  */
  YYSYMBOL_DEF_STRING = 11,                /* DEF_STRING  */
  YYSYMBOL_DEF_VOID = 12,                  /* DEF_VOID  */
  YYSYMBOL_EQ = 13,                        /* EQ  */
  YYSYMBOL_END = 14,                       /* END  */
  YYSYMBOL_LB = 15,                        /* LB  */
  YYSYMBOL_RB = 16,                        /* RB  */
  YYSYMBOL_LC = 17,                        /* LC  */
  YYSYMBOL_RC = 18,                        /* RC  */
  YYSYMBOL_COLON = 19,                     /* COLON  */
  YYSYMBOL_COMMA = 20,                     /* COMMA  */
  YYSYMBOL_CR = 21,                        /* CR  */
  YYSYMBOL_YYACCEPT = 22,                  /* $accept  */
  YYSYMBOL_program = 23,                   /* program  */
  YYSYMBOL_line_list = 24,                 /* line_list  */
  YYSYMBOL_line = 25,                      /* line  */
  YYSYMBOL_sentence = 26,                  /* sentence  */
  YYSYMBOL_declaration = 27,               /* declaration  */
  YYSYMBOL_var_decl = 28,                  /* var_decl  */
  YYSYMBOL_func_decl = 29,                 /* func_decl  */
  YYSYMBOL_functioncall = 30,              /* functioncall  */
  YYSYMBOL_typed_paramlist = 31,           /* typed_paramlist  */
  YYSYMBOL_typed_param = 32,               /* typed_param  */
  YYSYMBOL_paramlist = 33,                 /* paramlist  */
  YYSYMBOL_param = 34                      /* param  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  23
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   112

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  22
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  13
/* YYNRULES -- Number of rules.  */
#define YYNRULES  51
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  99

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   276


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    77,    77,    79,    80,    81,    86,    87,    91,    92,
      95,    96,    98,   101,   104,   107,   110,   114,   119,   123,
     128,   132,   137,   141,   145,   149,   153,   158,   168,   201,
     206,   211,   217,   222,   227,   231,   235,   241,   242,   243,
     244,   247,   252,   257,   261,   265,   271,   290,   291,   292,
     293,   294
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INT", "FLOAT", "CHAR",
  "STRING", "ID", "DEF_INT", "DEF_FLOAT", "DEF_CHAR", "DEF_STRING",
  "DEF_VOID", "EQ", "END", "LB", "RB", "LC", "RC", "COLON", "COMMA", "CR",
  "$accept", "program", "line_list", "line", "sentence", "declaration",
  "var_decl", "func_decl", "functioncall", "typed_paramlist",
  "typed_param", "paramlist", "param", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-7)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-46)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      43,    33,    -1,    34,    50,    70,    76,    -7,    36,     0,
      -7,    16,    -7,    -7,    -7,    -7,    12,    19,    30,    46,
      55,    57,    47,    -7,    65,    -7,    -7,    -7,    -7,    -7,
      -7,    -7,    -7,    13,    -7,    68,    26,    71,    35,    -7,
      73,    63,    -7,    74,    58,    -7,    77,    83,    -7,    -6,
      -7,    -7,    78,    75,    79,    80,    81,    -7,    82,    84,
      -7,    85,    86,    -7,    87,    88,    -7,    89,    90,    97,
      98,    99,    29,    -7,    -7,    -7,    -7,    -7,    -7,    -7,
      -7,    -7,    -7,    -7,    -7,    -7,    -7,    -7,    -7,    -7,
      -7,    -7,    91,    64,    72,    -7,    -7,    93,    -7
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     7,     0,     0,
       3,     0,     8,    10,    11,     9,     0,     0,     0,     0,
       0,     0,     0,     1,     0,     4,     6,    51,    47,    48,
      49,    50,    46,     0,    41,    51,     0,     0,     0,    12,
       0,     0,    13,     0,     0,    14,     0,     0,    15,    36,
       5,    44,     0,     0,     0,    44,     0,    23,     0,     0,
      24,     0,     0,    25,     0,     0,    26,     0,     0,     0,
       0,     0,     0,    32,    31,    43,    42,    29,    30,    28,
      16,    17,    19,    18,    21,    20,    22,    37,    38,    39,
      40,    35,     0,     0,     0,    34,    33,     0,    27
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
      -7,    -7,    -7,   100,    -7,    -7,    -7,    -7,    -7,    -7,
      17,    94,    59
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     8,     9,    10,    11,    12,    13,    14,    15,    72,
      73,    33,    34
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      -2,    24,    68,    69,    70,    71,    18,     1,     2,     3,
       4,     5,     6,    27,    51,    28,    29,    30,    31,    32,
      35,     7,    28,    29,    30,    31,    32,    55,   -45,    52,
      91,    37,   -45,    53,    16,   -45,    23,    26,    58,   -45,
      59,    19,    56,    38,    39,    92,    53,    40,    17,    93,
       1,     2,     3,     4,     5,     6,    43,    20,    46,    41,
      42,    64,    49,    65,     7,    95,    61,    62,    44,    45,
      47,    48,    68,    69,    70,    71,    75,    21,    28,    29,
      30,    31,    32,    22,    54,    57,    50,    60,    63,    67,
      97,    66,    74,    77,    78,    79,    80,    87,    81,    82,
      83,    84,    85,    86,    88,    89,    90,    98,    94,    25,
      96,    36,    76
};

static const yytype_int8 yycheck[] =
{
       0,     1,     8,     9,    10,    11,     7,     7,     8,     9,
      10,    11,    12,     1,     1,     3,     4,     5,     6,     7,
       1,    21,     3,     4,     5,     6,     7,     1,    16,    16,
       1,     1,    20,    20,     1,    16,     0,    21,     3,    20,
       5,     7,    16,    13,    14,    16,    20,     1,    15,    20,
       7,     8,     9,    10,    11,    12,     1,     7,     1,    13,
      14,     3,    15,     5,    21,     1,     3,     4,    13,    14,
      13,    14,     8,     9,    10,    11,     1,     7,     3,     4,
       5,     6,     7,     7,    16,    14,    21,    14,    14,     6,
      18,    14,    14,    14,    14,    14,    14,     7,    14,    14,
      14,    14,    14,    14,     7,     7,     7,    14,    17,     9,
      93,    17,    53
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     7,     8,     9,    10,    11,    12,    21,    23,    24,
      25,    26,    27,    28,    29,    30,     1,    15,     7,     7,
       7,     7,     7,     0,     1,    25,    21,     1,     3,     4,
       5,     6,     7,    33,    34,     1,    33,     1,    13,    14,
       1,    13,    14,     1,    13,    14,     1,    13,    14,    15,
      21,     1,    16,    20,    16,     1,    16,    14,     3,     5,
      14,     3,     4,    14,     3,     5,    14,     6,     8,     9,
      10,    11,    31,    32,    14,     1,    34,    14,    14,    14,
      14,    14,    14,    14,    14,    14,    14,     7,     7,     7,
       7,     1,    16,    20,    17,     1,    32,    18,    14
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    22,    23,    24,    24,    24,    25,    25,    26,    26,
      27,    27,    28,    28,    28,    28,    28,    28,    28,    28,
      28,    28,    28,    28,    28,    28,    28,    29,    30,    30,
      30,    30,    31,    31,    31,    31,    31,    32,    32,    32,
      32,    33,    33,    33,    33,    33,    34,    34,    34,    34,
      34,    34
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     3,     2,     1,     1,     1,
       1,     1,     3,     3,     3,     3,     5,     5,     5,     5,
       5,     5,     5,     4,     4,     4,     4,     8,     5,     5,
       5,     5,     1,     3,     3,     2,     0,     2,     2,     2,
       2,     1,     3,     3,     2,     0,     1,     1,     1,     1,
       1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 5: /* line_list: line_list error CR  */
#line 81 "syntax.y"
                              { 
              fprintf(stderr, "Error in line, recovered by skipping line\n");
          }
#line 1568 "y.tab.c"
    break;

  case 12: /* var_decl: DEF_INT ID END  */
#line 98 "syntax.y"
                         { 
            add_symbol((yyvsp[-1].s), "int");
        }
#line 1576 "y.tab.c"
    break;

  case 13: /* var_decl: DEF_FLOAT ID END  */
#line 101 "syntax.y"
                           { 
            add_symbol((yyvsp[-1].s), "float");
        }
#line 1584 "y.tab.c"
    break;

  case 14: /* var_decl: DEF_CHAR ID END  */
#line 104 "syntax.y"
                          { 
            add_symbol((yyvsp[-1].s), "char");
        }
#line 1592 "y.tab.c"
    break;

  case 15: /* var_decl: DEF_STRING ID END  */
#line 107 "syntax.y"
                            { 
            add_symbol((yyvsp[-1].s), "string");
        }
#line 1600 "y.tab.c"
    break;

  case 16: /* var_decl: DEF_INT ID EQ INT END  */
#line 110 "syntax.y"
                                { 
            Symbol* sym = add_symbol((yyvsp[-3].s), "int");
            set_symbol_value(sym, &(yyvsp[-1].i));
        }
#line 1609 "y.tab.c"
    break;

  case 17: /* var_decl: DEF_INT ID EQ CHAR END  */
#line 114 "syntax.y"
                                 { 
            Symbol* sym = add_symbol((yyvsp[-3].s), "int");
            int value = (int)(yyvsp[-1].c);
            set_symbol_value(sym, &value);
        }
#line 1619 "y.tab.c"
    break;

  case 18: /* var_decl: DEF_FLOAT ID EQ FLOAT END  */
#line 119 "syntax.y"
                                    { 
            Symbol* sym = add_symbol((yyvsp[-3].s), "float");
            set_symbol_value(sym, &(yyvsp[-1].f));
        }
#line 1628 "y.tab.c"
    break;

  case 19: /* var_decl: DEF_FLOAT ID EQ INT END  */
#line 123 "syntax.y"
                                  { 
            Symbol* sym = add_symbol((yyvsp[-3].s), "float");
            float value = (float)(yyvsp[-1].i);
            set_symbol_value(sym, &value);
        }
#line 1638 "y.tab.c"
    break;

  case 20: /* var_decl: DEF_CHAR ID EQ CHAR END  */
#line 128 "syntax.y"
                                  { 
            Symbol* sym = add_symbol((yyvsp[-3].s), "char");
            set_symbol_value(sym, &(yyvsp[-1].c));
        }
#line 1647 "y.tab.c"
    break;

  case 21: /* var_decl: DEF_CHAR ID EQ INT END  */
#line 132 "syntax.y"
                                 { 
            Symbol* sym = add_symbol((yyvsp[-3].s), "char");
            char value = (char)(yyvsp[-1].i);
            set_symbol_value(sym, &value);
        }
#line 1657 "y.tab.c"
    break;

  case 22: /* var_decl: DEF_STRING ID EQ STRING END  */
#line 137 "syntax.y"
                                      { 
            Symbol* sym = add_symbol((yyvsp[-3].s), "string");
            set_symbol_value(sym, (yyvsp[-1].s));
        }
#line 1666 "y.tab.c"
    break;

  case 23: /* var_decl: DEF_INT ID error END  */
#line 141 "syntax.y"
                               { 
            fprintf(stderr, "Error in int declaration, recovered\n");
            add_symbol((yyvsp[-2].s), "int");
        }
#line 1675 "y.tab.c"
    break;

  case 24: /* var_decl: DEF_FLOAT ID error END  */
#line 145 "syntax.y"
                                 { 
            fprintf(stderr, "Error in float declaration, recovered\n");
            add_symbol((yyvsp[-2].s), "float");
        }
#line 1684 "y.tab.c"
    break;

  case 25: /* var_decl: DEF_CHAR ID error END  */
#line 149 "syntax.y"
                                { 
            fprintf(stderr, "Error in char declaration, recovered\n");
            add_symbol((yyvsp[-2].s), "char");
        }
#line 1693 "y.tab.c"
    break;

  case 26: /* var_decl: DEF_STRING ID error END  */
#line 153 "syntax.y"
                                  { 
            fprintf(stderr, "Error in string declaration, recovered\n");
            add_symbol((yyvsp[-2].s), "string");
        }
#line 1702 "y.tab.c"
    break;

  case 27: /* func_decl: DEF_VOID ID LB typed_paramlist RB LC RC END  */
#line 158 "syntax.y"
                                                       {
    // 存储函数声明信息
    char** param_types = (char**)malloc(sizeof(char*) * (yyvsp[-4].param_info).param_count);
    for (int i = 0; i < (yyvsp[-4].param_info).param_count; i++) {
        param_types[i] = strdup((yyvsp[-4].param_info).param_types[i]);
    }
    add_function((yyvsp[-6].s), param_types, (yyvsp[-4].param_info).param_count);
    fprintf(stderr, "Function '%s' declared with %d parameters\n", (yyvsp[-6].s), (yyvsp[-4].param_info).param_count);
}
#line 1716 "y.tab.c"
    break;

  case 28: /* functioncall: ID LB paramlist RB END  */
#line 168 "syntax.y"
                                     { 
    Function* func = find_function((yyvsp[-4].s));
    if (func != NULL) {
        // 检查参数数量匹配
        if ((yyvsp[-2].param_info).param_count != func->param_count) {
            fprintf(stderr, "Error: Function '%s' expects %d parameters but got %d\n", 
                    (yyvsp[-4].s), func->param_count, (yyvsp[-2].param_info).param_count);
        } else {
            // 检查参数类型匹配
            int type_match = 1;
            for (int i = 0; i < func->param_count; i++) {
                if (strcmp((yyvsp[-2].param_info).param_types[i], func->param_types[i]) != 0) {
                    fprintf(stderr, "Error: Parameter %d type mismatch in function '%s': expected '%s', got '%s'\n", 
                            i+1, (yyvsp[-4].s), func->param_types[i], (yyvsp[-2].param_info).param_types[i]);
                    type_match = 0;
                }
            }
            if (type_match) {
                fprintf(stderr, "Function call '%s' with %d parameters: type check passed\n", (yyvsp[-4].s), func->param_count);
                generate_call((yyvsp[-4].s));
            }
        }
    } else {
        fprintf(stderr, "Error: Undefined function '%s'\n", (yyvsp[-4].s));
    }
    // 释放参数类型内存
    if ((yyvsp[-2].param_info).param_types != NULL) {
        for (int i = 0; i < (yyvsp[-2].param_info).param_count; i++) {
            free((yyvsp[-2].param_info).param_types[i]);
        }
        free((yyvsp[-2].param_info).param_types);
    }
}
#line 1754 "y.tab.c"
    break;

  case 29: /* functioncall: ID LB error RB END  */
#line 201 "syntax.y"
                     { 
    fprintf(stderr, "Error in function call '%s': recovered by skipping invalid parameters\n", (yyvsp[-4].s));
    // 尝试生成调用，即使参数有错误
    generate_call((yyvsp[-4].s));
}
#line 1764 "y.tab.c"
    break;

  case 30: /* functioncall: ID LB paramlist error END  */
#line 206 "syntax.y"
                            { 
    fprintf(stderr, "Missing closing parenthesis in function call '%s', recovered\n", (yyvsp[-4].s));
    // 尝试生成调用，即使参数有错误
    generate_call((yyvsp[-4].s));
}
#line 1774 "y.tab.c"
    break;

  case 31: /* functioncall: ID error paramlist RB END  */
#line 211 "syntax.y"
                            { 
    fprintf(stderr, "Missing opening parenthesis in function call '%s', recovered\n", (yyvsp[-4].s));
    // 尝试生成调用，即使参数有错误
    generate_call((yyvsp[-4].s));
}
#line 1784 "y.tab.c"
    break;

  case 32: /* typed_paramlist: typed_param  */
#line 217 "syntax.y"
                             { 
              (yyval.param_info).param_types = (char**)malloc(sizeof(char*));
              (yyval.param_info).param_types[0] = strdup((yyvsp[0].s));
              (yyval.param_info).param_count = 1;
          }
#line 1794 "y.tab.c"
    break;

  case 33: /* typed_paramlist: typed_paramlist COMMA typed_param  */
#line 222 "syntax.y"
                                             { 
              (yyval.param_info).param_types = (char**)realloc((yyvsp[-2].param_info).param_types, sizeof(char*) * ((yyvsp[-2].param_info).param_count + 1));
              (yyval.param_info).param_types[(yyvsp[-2].param_info).param_count] = strdup((yyvsp[0].s));
              (yyval.param_info).param_count = (yyvsp[-2].param_info).param_count + 1;
          }
#line 1804 "y.tab.c"
    break;

  case 34: /* typed_paramlist: typed_paramlist COMMA error  */
#line 227 "syntax.y"
                                       { 
              fprintf(stderr, "Error in parameter list, recovered by skipping\n");
              (yyval.param_info) = (yyvsp[-2].param_info);
          }
#line 1813 "y.tab.c"
    break;

  case 35: /* typed_paramlist: typed_paramlist error  */
#line 231 "syntax.y"
                                 { 
              fprintf(stderr, "Error in parameter list, recovered\n");
              (yyval.param_info) = (yyvsp[-1].param_info);
          }
#line 1822 "y.tab.c"
    break;

  case 36: /* typed_paramlist: %empty  */
#line 235 "syntax.y"
                       { 
              (yyval.param_info).param_types = NULL;
              (yyval.param_info).param_count = 0;
          }
#line 1831 "y.tab.c"
    break;

  case 37: /* typed_param: DEF_INT ID  */
#line 241 "syntax.y"
                        { (yyval.s) = strdup("int"); }
#line 1837 "y.tab.c"
    break;

  case 38: /* typed_param: DEF_FLOAT ID  */
#line 242 "syntax.y"
                         { (yyval.s) = strdup("float"); }
#line 1843 "y.tab.c"
    break;

  case 39: /* typed_param: DEF_CHAR ID  */
#line 243 "syntax.y"
                        { (yyval.s) = strdup("char"); }
#line 1849 "y.tab.c"
    break;

  case 40: /* typed_param: DEF_STRING ID  */
#line 244 "syntax.y"
                          { (yyval.s) = strdup("string"); }
#line 1855 "y.tab.c"
    break;

  case 41: /* paramlist: param  */
#line 247 "syntax.y"
                 { 
              (yyval.param_info).param_types = (char**)malloc(sizeof(char*));
              (yyval.param_info).param_types[0] = strdup((yyvsp[0].s));
              (yyval.param_info).param_count = 1;
          }
#line 1865 "y.tab.c"
    break;

  case 42: /* paramlist: paramlist COMMA param  */
#line 252 "syntax.y"
                                 { 
              (yyval.param_info).param_types = (char**)realloc((yyvsp[-2].param_info).param_types, sizeof(char*) * ((yyvsp[-2].param_info).param_count + 1));
              (yyval.param_info).param_types[(yyvsp[-2].param_info).param_count] = strdup((yyvsp[0].s));
              (yyval.param_info).param_count = (yyvsp[-2].param_info).param_count + 1;
          }
#line 1875 "y.tab.c"
    break;

  case 43: /* paramlist: paramlist COMMA error  */
#line 257 "syntax.y"
                                 { 
              fprintf(stderr, "Error in parameter list, recovered by skipping\n");
              (yyval.param_info) = (yyvsp[-2].param_info);
          }
#line 1884 "y.tab.c"
    break;

  case 44: /* paramlist: paramlist error  */
#line 261 "syntax.y"
                           { 
              fprintf(stderr, "Error in parameter list, recovered\n");
              (yyval.param_info) = (yyvsp[-1].param_info);
          }
#line 1893 "y.tab.c"
    break;

  case 45: /* paramlist: %empty  */
#line 265 "syntax.y"
                       { 
              (yyval.param_info).param_types = NULL;
              (yyval.param_info).param_count = 0;
          }
#line 1902 "y.tab.c"
    break;

  case 46: /* param: ID  */
#line 271 "syntax.y"
          { 
          Symbol* sym = find_symbol((yyvsp[0].s));
          if (sym != NULL && sym->is_initialized) {
              generate_push_symbol(sym);
              (yyval.s) = strdup(sym->type);
          } else {
              fprintf(stderr, "Error: Undefined or uninitialized variable '%s'\n", (yyvsp[0].s));
              // 错误恢复：使用默认值
              if (sym != NULL) {
                  fprintf(stderr, "Recovery: Using default value for '%s'\n", (yyvsp[0].s));
                  generate_push_symbol(sym);
                  (yyval.s) = strdup(sym->type);
              } else {
                  fprintf(stderr, "Recovery: Pushing default value 0\n");
                  generate_ipush(0);
                  (yyval.s) = strdup("int"); // 默认类型
              }
          }
      }
#line 1926 "y.tab.c"
    break;

  case 47: /* param: INT  */
#line 290 "syntax.y"
           { generate_ipush((yyvsp[0].i)); (yyval.s) = strdup("int"); }
#line 1932 "y.tab.c"
    break;

  case 48: /* param: FLOAT  */
#line 291 "syntax.y"
             { generate_fpush((yyvsp[0].f)); (yyval.s) = strdup("float"); }
#line 1938 "y.tab.c"
    break;

  case 49: /* param: CHAR  */
#line 292 "syntax.y"
            { generate_cpush((yyvsp[0].c)); (yyval.s) = strdup("char"); }
#line 1944 "y.tab.c"
    break;

  case 50: /* param: STRING  */
#line 293 "syntax.y"
              { generate_spush((yyvsp[0].s)); (yyval.s) = strdup("string"); }
#line 1950 "y.tab.c"
    break;

  case 51: /* param: error  */
#line 294 "syntax.y"
             { 
          fprintf(stderr, "Error in parameter, recovered by skipping\n");
          // 错误恢复：跳过错误的参数
          generate_ipush(0);
          (yyval.s) = strdup("int");
      }
#line 1961 "y.tab.c"
    break;


#line 1965 "y.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 301 "syntax.y"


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
