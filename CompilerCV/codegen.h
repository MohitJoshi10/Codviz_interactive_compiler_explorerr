#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include <stdio.h>

void generate_code(ast_node* root);
void generate_tac(ast_node* node, FILE* out);
void ast_to_dot(ast_node* node, FILE* out);

#endif // CODEGEN_H 