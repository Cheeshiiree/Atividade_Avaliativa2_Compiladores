/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 1 "parser.y"

#include "ast.h"

#line 53 "parser.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    TK_PROGRAMA = 258,             /* TK_PROGRAMA  */
    TK_FIMPROG = 259,              /* TK_FIMPROG  */
    TK_INTEIRO = 260,              /* TK_INTEIRO  */
    TK_REAL = 261,                 /* TK_REAL  */
    TK_LISTAINT = 262,             /* TK_LISTAINT  */
    TK_LISTAREAL = 263,            /* TK_LISTAREAL  */
    TK_LEIA = 264,                 /* TK_LEIA  */
    TK_ESCREVA = 265,              /* TK_ESCREVA  */
    TK_SE = 266,                   /* TK_SE  */
    TK_ENTAO = 267,                /* TK_ENTAO  */
    TK_SENAO = 268,                /* TK_SENAO  */
    TK_FIMSE = 269,                /* TK_FIMSE  */
    TK_FACA = 270,                 /* TK_FACA  */
    TK_ENQUANTO = 271,             /* TK_ENQUANTO  */
    TK_MA = 272,                   /* TK_MA  */
    TK_ME = 273,                   /* TK_ME  */
    TK_IG = 274,                   /* TK_IG  */
    TK_OU = 275,                   /* TK_OU  */
    TK_EE = 276,                   /* TK_EE  */
    TK_NAO = 277,                  /* TK_NAO  */
    TK_SOMA = 278,                 /* TK_SOMA  */
    TK_SUB = 279,                  /* TK_SUB  */
    TK_MULT = 280,                 /* TK_MULT  */
    TK_DIV = 281,                  /* TK_DIV  */
    TK_ATRIB = 282,                /* TK_ATRIB  */
    TK_PONTO = 283,                /* TK_PONTO  */
    TK_VIRGULA = 284,              /* TK_VIRGULA  */
    TK_ABREPAR = 285,              /* TK_ABREPAR  */
    TK_FECHAPAR = 286,             /* TK_FECHAPAR  */
    TK_ABRECOL = 287,              /* TK_ABRECOL  */
    TK_FECHACOL = 288,             /* TK_FECHACOL  */
    TK_ID = 289,                   /* TK_ID  */
    TK_NUMINT = 290,               /* TK_NUMINT  */
    TK_NUMREAL = 291,              /* TK_NUMREAL  */
    TK_MSG = 292                   /* TK_MSG  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 17 "parser.y"
 No *no; 

#line 110 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
