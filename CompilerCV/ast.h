#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include "symtab.h"

typedef enum {
    AST_NUMBER,
    AST_IDENTIFIER,
    AST_ASSIGN,
    AST_PLUS, AST_MINUS, AST_TIMES, AST_DIVIDE,
    AST_EQ, AST_NE, AST_LT, AST_GT, AST_LE, AST_GE,
    AST_AND, AST_OR, AST_NOT,
    AST_IF, AST_IFELSE, AST_WHILE,
    AST_SEQUENCE
} ast_type_t;

struct ast_node {
    ast_type_t type;
    char* sval;
    int ival;
    struct ast_node* left;
    struct ast_node* right;
};

typedef struct ast_node ast_node;

ast_node* create_ast_node(ast_type_t type, ast_node* left, ast_node* right);
ast_node* create_ast_leaf(ast_type_t type, char* sval);
ast_node* create_ast_leaf_int(ast_type_t type, int ival);
void print_ast(ast_node* node, int indent);
void free_ast(ast_node* node);
void semantic_check(ast_node* node, symtab_t* tab);

#endif // AST_H 