#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "globals.h"
#include "ast.h"
#include "symtab.h"
#include "codegen.h"
#include "interpreter.h"

extern int yyparse();
extern FILE* yyin;

int main(int argc, char** argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("fopen");
            return 1;
        }
    }
    symtab = create_symtab();
    printf("Parsing...\n");
    if (yyparse() == 0) {
        printf("\nAST:\n");
        if (ast_root) {
            print_ast(ast_root, 0);
        } else {
            printf("(empty AST)\n");
        }
        printf("\nSymbol Table:\n");
        print_symbol_table(symtab);
        printf("\nSemantic analysis:\n");
        semantic_check(ast_root, symtab);
        printf("Semantic analysis complete.\n");
        printf("\nThree-Address Code (TAC):\n");
        if (ast_root) {
            generate_tac(ast_root, stdout);
            fprintf(stdout, "HALT\n");
        } else {
            printf("(no TAC generated)\n");
        }
        FILE* tac = fopen("tac.txt", "w");
        if (tac) {
            generate_tac(ast_root, tac);
            fprintf(tac, "HALT\n");
            fclose(tac);
            interpret_tac_file("tac.txt");
        }
        if (argc > 2 && strcmp(argv[2], "--dot") == 0) {
            FILE* dot = fopen("ast.dot", "w");
            if (dot) {
                fprintf(dot, "digraph AST {\n");
                ast_to_dot(ast_root, dot);
                fprintf(dot, "}\n");
                fclose(dot);
                int ret = system("dot -Tpng ast.dot -o ast.png");
                if (ret == 0) {
                    printf("AST image written to ast.png\n");
                } else {
                    printf("Failed to generate ast.png. Is Graphviz installed?\n");
                }
            } else {
                printf("Failed to open ast.dot for writing.\n");
            }
        }
    } else {
        printf("Parse failed.\n");
    }
    free_ast(ast_root);
    free_symtab(symtab);
    if (argc > 1) fclose(yyin);
    fflush(stdout);
    fflush(stderr);
    printf("END OF MAIN\n");
    return 0;
} 