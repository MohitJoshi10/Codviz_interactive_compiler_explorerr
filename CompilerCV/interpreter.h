#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <stdio.h>

void interpret_tac_file(const char* filename);
void interpret_tac_stream(FILE* in);

#endif // INTERPRETER_H 