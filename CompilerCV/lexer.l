%{
#include "parser.tab.h"
#include <stdlib.h>
#include <string.h>

extern int yylineno;
%}

%option noyywrap

%%

[ \t\r]+        { /* ignore whitespace */ }
\r?\n           { yylineno++; }
"//".*          { /* ignore single-line comments */ }

"if"            { printf("TOKEN: IF\n"); return IF; }
"else"          { printf("TOKEN: ELSE\n"); return ELSE; }
"while"         { printf("TOKEN: WHILE\n"); return WHILE; }

[0-9]+          { printf("TOKEN: INT_LITERAL %s\n", yytext); yylval.int_val = atoi(yytext); return INT_LITERAL; }
[a-zA-Z_][a-zA-Z0-9_]*  { printf("TOKEN: IDENTIFIER %s\n", yytext); yylval.str_val = strdup(yytext); return IDENTIFIER; }

"="             { printf("TOKEN: T_ASSIGN\n"); return T_ASSIGN; }
"=="            { printf("TOKEN: T_EQ\n"); return T_EQ; }
"!="            { printf("TOKEN: T_NE\n"); return T_NE; }
"<"             { printf("TOKEN: T_LT\n"); return T_LT; }
">"             { printf("TOKEN: T_GT\n"); return T_GT; }
"<="            { printf("TOKEN: T_LE\n"); return T_LE; }
">="            { printf("TOKEN: T_GE\n"); return T_GE; }

"+"             { printf("TOKEN: T_PLUS\n"); return T_PLUS; }
"-"             { printf("TOKEN: T_MINUS\n"); return T_MINUS; }
"*"             { printf("TOKEN: T_TIMES\n"); return T_TIMES; }
"/"             { printf("TOKEN: T_DIVIDE\n"); return T_DIVIDE; }

"&&"            { printf("TOKEN: T_AND\n"); return T_AND; }
"||"            { printf("TOKEN: T_OR\n"); return T_OR; }
"!"             { printf("TOKEN: T_NOT\n"); return T_NOT; }

"{"             { printf("TOKEN: LBRACE\n"); return LBRACE; }
"}"             { printf("TOKEN: RBRACE\n"); return RBRACE; }
"("             { printf("TOKEN: LPAREN\n"); return LPAREN; }
")"             { printf("TOKEN: RPAREN\n"); return RPAREN; }
";"             { printf("TOKEN: SEMICOLON\n"); return SEMICOLON; }

.               { fprintf(stderr, "Unknown character: %s\n", yytext); }

%% 