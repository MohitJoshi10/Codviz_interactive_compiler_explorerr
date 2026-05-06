#include "ast.h"
#include "symtab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ast_node* create_ast_node(ast_type_t type, ast_node* left, ast_node* right) {
    ast_node* node = (ast_node*)malloc(sizeof(ast_node));
    node->type = type;
    node->sval = NULL;
    node->ival = 0;
    node->left = left;
    node->right = right;
    return node;
}

ast_node* create_ast_leaf(ast_type_t type, char* sval) {
    ast_node* node = (ast_node*)malloc(sizeof(ast_node));
    node->type = type;
    node->sval = sval ? strdup(sval) : NULL;
    node->ival = 0;
    node->left = node->right = NULL;
    return node;
}

ast_node* create_ast_leaf_int(ast_type_t type, int ival) {
    ast_node* node = (ast_node*)malloc(sizeof(ast_node));
    node->type = type;
    node->sval = NULL;
    node->ival = ival;
    node->left = node->right = NULL;
    return node;
}

void print_ast(ast_node* node, int indent) {
    if (!node) return;
    for (int i = 0; i < indent; ++i) printf("  ");
    switch (node->type) {
        case AST_NUMBER:     printf("NUMBER: %d\n", node->ival); break;
        case AST_IDENTIFIER: printf("IDENTIFIER: %s\n", node->sval); break;
        case AST_ASSIGN:     printf("ASSIGN\n"); break;
        case AST_PLUS:       printf("PLUS\n"); break;
        case AST_MINUS:      printf("MINUS\n"); break;
        case AST_TIMES:      printf("TIMES\n"); break;
        case AST_DIVIDE:     printf("DIVIDE\n"); break;
        case AST_EQ:         printf("EQ\n"); break;
        case AST_NE:         printf("NE\n"); break;
        case AST_LT:         printf("LT\n"); break;
        case AST_GT:         printf("GT\n"); break;
        case AST_LE:         printf("LE\n"); break;
        case AST_GE:         printf("GE\n"); break;
        case AST_AND:        printf("AND\n"); break;
        case AST_OR:         printf("OR\n"); break;
        case AST_NOT:        printf("NOT\n"); break;
        case AST_IF:         printf("IF\n"); break;
        case AST_IFELSE:     printf("IFELSE\n"); break;
        case AST_WHILE:      printf("WHILE\n"); break;
        case AST_SEQUENCE:   printf("SEQUENCE\n"); break;
        default:             printf("UNKNOWN\n"); break;
    }
    if (node->left)  print_ast(node->left, indent + 1);
    if (node->right) print_ast(node->right, indent + 1);
}

void free_ast(ast_node* node) {
    if (!node) return;
    if (node->sval) free(node->sval);
    free_ast(node->left);
    free_ast(node->right);
    free(node);
}

void semantic_check(ast_node* node, symtab_t* tab) {
    static int error_found = 0;
    error_found = 0;
    void check(ast_node* n, symtab_t* t) {
        if (!n) return;
        switch (n->type) {
            case AST_ASSIGN:
                if (!has_symbol(t, n->left->sval)) {
                    printf("Semantic error: Variable '%s' assigned before declaration.\n", n->left->sval);
                    error_found = 1;
                }
                check(n->right, t);
                break;
            case AST_IDENTIFIER:
                if (!has_symbol(t, n->sval)) {
                    printf("Semantic error: Variable '%s' used before declaration.\n", n->sval);
                    error_found = 1;
                }
                break;
            default:
                check(n->left, t);
                check(n->right, t);
                break;
        }
    }
    check(node, tab);
    if (!error_found) {
        printf("No semantic errors.\n");
    }
} 