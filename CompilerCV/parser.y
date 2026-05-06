%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symtab.h"
#include "globals.h"
#include "codegen.h"

extern int yylex();
extern void yyerror(const char* s);
extern int yylineno;

extern struct ast_node* ast_root;
%}

%union {
    int int_val;
    char* str_val;
    struct ast_node* ast_node;
}

%token <int_val> INT_LITERAL
%token <str_val> IDENTIFIER
%token IF ELSE WHILE
%token LBRACE RBRACE LPAREN RPAREN
%token T_ASSIGN T_EQ T_NE T_LT T_GT T_LE T_GE
%token T_PLUS T_MINUS T_TIMES T_DIVIDE
%token T_AND T_OR T_NOT
%token SEMICOLON

%type <ast_node> program stmt_list stmt assignment if_stmt while_stmt block expr cond

%left T_OR
%left T_AND
%left T_EQ T_NE
%left T_LT T_GT T_LE T_GE
%left T_PLUS T_MINUS
%left T_TIMES T_DIVIDE
%right T_NOT

%%

program: stmt_list {
    ast_root = $1;
    printf("Parse complete. AST created.\n");
    print_symbol_table(symtab);
}

stmt_list: stmt { $$ = $1; }
         | stmt_list stmt {
             $$ = create_ast_node(AST_SEQUENCE, $1, $2);
         }
         | /* empty */ {
             $$ = NULL;
         }
         | error {
             $$ = NULL;
         }

stmt: assignment SEMICOLON { $$ = $1; }
    | if_stmt { $$ = $1; }
    | while_stmt { $$ = $1; }
    | block { $$ = $1; }
    | expr SEMICOLON { $$ = $1; }

assignment: IDENTIFIER T_ASSIGN expr {
    add_symbol(symtab, $1);
    $$ = create_ast_node(AST_ASSIGN, create_ast_leaf(AST_IDENTIFIER, $1), $3);
}

block: LBRACE stmt_list RBRACE { $$ = $2; }

if_stmt: IF LPAREN cond RPAREN stmt {
    $$ = create_ast_node(AST_IF, $3, $5);
}
| IF LPAREN cond RPAREN stmt ELSE stmt {
    $$ = create_ast_node(AST_IFELSE, $3, create_ast_node(AST_SEQUENCE, $5, $7));
}

while_stmt: WHILE LPAREN cond RPAREN stmt {
    $$ = create_ast_node(AST_WHILE, $3, $5);
}

cond: expr T_EQ expr { $$ = create_ast_node(AST_EQ, $1, $3); }
    | expr T_NE expr { $$ = create_ast_node(AST_NE, $1, $3); }
    | expr T_LT expr { $$ = create_ast_node(AST_LT, $1, $3); }
    | expr T_GT expr { $$ = create_ast_node(AST_GT, $1, $3); }
    | expr T_LE expr { $$ = create_ast_node(AST_LE, $1, $3); }
    | expr T_GE expr { $$ = create_ast_node(AST_GE, $1, $3); }
    | cond T_AND cond { $$ = create_ast_node(AST_AND, $1, $3); }
    | cond T_OR cond { $$ = create_ast_node(AST_OR, $1, $3); }
    | T_NOT cond { $$ = create_ast_node(AST_NOT, $2, NULL); }
    | LPAREN cond RPAREN { $$ = $2; }

expr: expr T_PLUS expr { $$ = create_ast_node(AST_PLUS, $1, $3); }
    | expr T_MINUS expr { $$ = create_ast_node(AST_MINUS, $1, $3); }
    | expr T_TIMES expr { $$ = create_ast_node(AST_TIMES, $1, $3); }
    | expr T_DIVIDE expr { $$ = create_ast_node(AST_DIVIDE, $1, $3); }
    | LPAREN expr RPAREN { $$ = $2; }
    | INT_LITERAL { $$ = create_ast_leaf_int(AST_NUMBER, $1); }
    | IDENTIFIER {
        $$ = create_ast_leaf(AST_IDENTIFIER, $1);
    }

%%

void yyerror(const char* s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
} 