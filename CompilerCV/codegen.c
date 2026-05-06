#include "codegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int temp_count = 0;
static int label_count = 0;

static char* new_temp() {
    char* buf = (char*)malloc(16);
    sprintf(buf, "t%d", ++temp_count);
    return buf;
}

static char* new_label() {
    char* buf = (char*)malloc(16);
    sprintf(buf, "L%d", ++label_count);
    return buf;
}

static char* gen_tac(ast_node* node, FILE* out);

void generate_code(ast_node* root) {
    temp_count = 0;
    label_count = 0;
    printf("\nThree-Address Code (TAC):\n");
    generate_tac(root, stdout);
}

void generate_tac(ast_node* node, FILE* out) {
    if (!node) return;
    if (node->type == AST_SEQUENCE) {
        generate_tac(node->left, out);
        generate_tac(node->right, out);
    } else {
        gen_tac(node, out);
    }
    fprintf(out, "HALT\n");
}

static char* gen_tac(ast_node* node, FILE* out) {
    if (!node) return NULL;
    char *t1, *t2, *res;
    switch (node->type) {
        case AST_ASSIGN:
            t1 = gen_tac(node->right, out);
            fprintf(out, "%s = %s\n", node->left->sval, t1);
            free(t1);
            break;
        case AST_PLUS: case AST_MINUS: case AST_TIMES: case AST_DIVIDE:
        case AST_EQ: case AST_NE: case AST_LT: case AST_GT: case AST_LE: case AST_GE:
        case AST_AND: case AST_OR:
            t1 = gen_tac(node->left, out);
            t2 = gen_tac(node->right, out);
            res = new_temp();
            const char* op;
            switch (node->type) {
                case AST_PLUS: op = "+"; break;
                case AST_MINUS: op = "-"; break;
                case AST_TIMES: op = "*"; break;
                case AST_DIVIDE: op = "/"; break;
                case AST_EQ: op = "=="; break;
                case AST_NE: op = "!="; break;
                case AST_LT: op = "<"; break;
                case AST_GT: op = ">"; break;
                case AST_LE: op = "<="; break;
                case AST_GE: op = ">="; break;
                case AST_AND: op = "&&"; break;
                case AST_OR: op = "||"; break;
                default: op = "?"; break;
            }
            fprintf(out, "%s = %s %s %s\n", res, t1, op, t2);
            free(t1); free(t2);
            return res;
        case AST_NOT:
            t1 = gen_tac(node->left, out);
            res = new_temp();
            fprintf(out, "%s = !%s\n", res, t1);
            free(t1);
            return res;
        case AST_NUMBER:
            res = (char*)malloc(16);
            sprintf(res, "%d", node->ival);
            return res;
        case AST_IDENTIFIER:
            return strdup(node->sval);
        case AST_IF: {
            char* cond = gen_tac(node->left, out);
            char* l_end = new_label();
            fprintf(out, "if_false %s goto %s\n", cond, l_end);
            generate_tac(node->right, out);
            fprintf(out, "%s:\n", l_end);
            free(cond); free(l_end);
            break;
        }
        case AST_IFELSE: {
            char* cond = gen_tac(node->left, out);
            char* l_else = new_label();
            char* l_end = new_label();
            fprintf(out, "if_false %s goto %s\n", cond, l_else);
            generate_tac(node->right->left, out);
            fprintf(out, "goto %s\n", l_end);
            fprintf(out, "%s:\n", l_else);
            generate_tac(node->right->right, out);
            fprintf(out, "%s:\n", l_end);
            free(cond); free(l_else); free(l_end);
            break;
        }
        case AST_WHILE: {
            char* l_start = new_label();
            char* l_end = new_label();
            fprintf(out, "%s:\n", l_start);
            char* cond = gen_tac(node->left, out);
            fprintf(out, "if_false %s goto %s\n", cond, l_end);
            generate_tac(node->right, out);
            fprintf(out, "goto %s\n", l_start);
            fprintf(out, "%s:\n", l_end);
            free(cond); free(l_start); free(l_end);
            break;
        }
        default:
            break;
    }
    return NULL;
}

void ast_to_dot(ast_node* node, FILE* out) {
    static int node_id = 0;
    if (!node) return;
    int my_id = node_id++;
    const char* label;
    switch (node->type) {
        case AST_NUMBER: label = "NUMBER"; break;
        case AST_IDENTIFIER: label = "IDENT"; break;
        case AST_ASSIGN: label = "ASSIGN"; break;
        case AST_PLUS: label = "+"; break;
        case AST_MINUS: label = "-"; break;
        case AST_TIMES: label = "*"; break;
        case AST_DIVIDE: label = "/"; break;
        case AST_EQ: label = "=="; break;
        case AST_NE: label = "!="; break;
        case AST_LT: label = "<"; break;
        case AST_GT: label = ">"; break;
        case AST_LE: label = "<="; break;
        case AST_GE: label = ">="; break;
        case AST_AND: label = "&&"; break;
        case AST_OR: label = "||"; break;
        case AST_NOT: label = "!"; break;
        case AST_IF: label = "IF"; break;
        case AST_IFELSE: label = "IFELSE"; break;
        case AST_WHILE: label = "WHILE"; break;
        case AST_SEQUENCE: label = "SEQ"; break;
        default: label = "?"; break;
    }
    fprintf(out, "  node%d [label=\"%s\"]\n", my_id, label);
    if (node->left) {
        int left_id = node_id;
        ast_to_dot(node->left, out);
        fprintf(out, "  node%d -> node%d\n", my_id, left_id);
    }
    if (node->right) {
        int right_id = node_id;
        ast_to_dot(node->right, out);
        fprintf(out, "  node%d -> node%d\n", my_id, right_id);
    }
} 