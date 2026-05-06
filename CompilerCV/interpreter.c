#include "interpreter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VARS 256
#define MAX_LABELS 128
#define MAX_LINE 256

typedef struct { char name[32]; int value; } var_t;
typedef struct { char label[32]; long pos; } label_t;

static var_t vars[MAX_VARS];
static int var_count = 0;
static label_t labels[MAX_LABELS];
static int label_count = 0;

static int get_var(const char* name) {
    for (int i = 0; i < var_count; ++i) {
        if (strcmp(vars[i].name, name) == 0) return i;
    }
    strcpy(vars[var_count].name, name);
    vars[var_count].value = 0;
    return var_count++;
}

static int get_label(const char* label) {
    for (int i = 0; i < label_count; ++i) {
        if (strcmp(labels[i].label, label) == 0) return i;
    }
    return -1;
}

void interpret_tac_file(const char* filename) {
    FILE* in = fopen(filename, "r");
    if (!in) { perror("fopen"); return; }
    interpret_tac_stream(in);
    fclose(in);
}

void interpret_tac_stream(FILE* in) {
    var_count = 0;
    label_count = 0;
    char lines[1024][MAX_LINE];
    int line_count = 0;
    rewind(in);
    while (fgets(lines[line_count], MAX_LINE, in)) {
        if (strchr(lines[line_count], '\n')) *strchr(lines[line_count], '\n') = 0;
        char* s = lines[line_count];
        while (*s == ' ') ++s;
        if (s != lines[line_count]) memmove(lines[line_count], s, strlen(s) + 1);
        ++line_count;
    }
    for (int i = 0; i < line_count; ++i) {
        char* p = strchr(lines[i], ':');
        if (p && p[1] == 0) {
            strncpy(labels[label_count].label, lines[i], 31);
            labels[label_count].label[strlen(lines[i]) - 1] = 0;
            labels[label_count].pos = i;
            ++label_count;
        }
    }
    int pc = 0;
    int step_count = 0;
    while (pc < line_count) {
        char* line = lines[pc];
        if (line[0] == '\0') { ++pc; continue; }
        if (strcmp(line, "HALT") == 0) { break; }
        if (strchr(line, ':') && line[strlen(line) - 1] == ':') { ++pc; continue; }
        if (strncmp(line, "if_false ", 9) == 0) {
            char cond[32], label[32];
            sscanf(line, "if_false %31s goto %31s", cond, label);
            int v = vars[get_var(cond)].value;
            if (!v) {
                int l = get_label(label);
                if (l >= 0) { pc = labels[l].pos; continue; }
            }
        } else if (strncmp(line, "goto ", 5) == 0) {
            char label[32];
            sscanf(line, "goto %31s", label);
            int l = get_label(label);
            if (l >= 0) { pc = labels[l].pos; continue; }
        } else if (strchr(line, '=')) {
            char *eq = strchr(line, '=');
            if (!eq) { ++pc; continue; }
            char lhs[32], rhs[64];
            int len = eq - line;
            strncpy(lhs, line, len);
            lhs[len] = '\0';
            strcpy(rhs, eq + 1);
            char *l = lhs; while (*l == ' ') ++l;
            char *lend = l + strlen(l) - 1; while (lend > l && *lend == ' ') *lend-- = 0;
            char *r = rhs; while (*r == ' ') ++r;
            char *rend = r + strlen(r) - 1; while (rend > r && *rend == ' ') *rend-- = 0;
            char op1[32] = "", op[8] = "", op2[32] = "";
            int n = sscanf(r, "%31s %7s %31s", op1, op, op2);
            int idx = get_var(l);
            if (n == 3) {
                int v1 = (isdigit(op1[0]) || (op1[0] == '-' && isdigit(op1[1]))) ? atoi(op1) : vars[get_var(op1)].value;
                int v2 = (isdigit(op2[0]) || (op2[0] == '-' && isdigit(op2[1]))) ? atoi(op2) : vars[get_var(op2)].value;
                if (strcmp(op, "+") == 0) vars[idx].value = v1 + v2;
                else if (strcmp(op, "-") == 0) vars[idx].value = v1 - v2;
                else if (strcmp(op, "*") == 0) vars[idx].value = v1 * v2;
                else if (strcmp(op, "/") == 0) vars[idx].value = v2 ? v1 / v2 : 0;
                else if (strcmp(op, "==") == 0) vars[idx].value = v1 == v2;
                else if (strcmp(op, "!=") == 0) vars[idx].value = v1 != v2;
                else if (strcmp(op, "<") == 0) vars[idx].value = v1 < v2;
                else if (strcmp(op, ">") == 0) vars[idx].value = v1 > v2;
                else if (strcmp(op, "<=") == 0) vars[idx].value = v1 <= v2;
                else if (strcmp(op, ">=") == 0) vars[idx].value = v1 >= v2;
                else if (strcmp(op, "&&") == 0) vars[idx].value = v1 && v2;
                else if (strcmp(op, "||") == 0) vars[idx].value = v1 || v2;
            } else if (n == 1) {
                int v = (isdigit(op1[0]) || (op1[0] == '-' && isdigit(op1[1]))) ? atoi(op1) : vars[get_var(op1)].value;
                vars[idx].value = v;
            }
        }
        ++pc;
        ++step_count;
        if (step_count > 10000) { printf("[TAC-EXEC] ERROR: Exceeded 10,000 steps. Possible infinite loop.\n"); break; }
    }
    printf("\nFinal variable values:\n");
    for (int i = 0; i < var_count; ++i) {
        printf("  %s = %d\n", vars[i].name, vars[i].value);
    }
} 