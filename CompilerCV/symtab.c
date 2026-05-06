#include "symtab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

symtab_t* create_symtab() {
    symtab_t* tab = (symtab_t*)malloc(sizeof(symtab_t));
    tab->head = NULL;
    return tab;
}

void add_symbol(symtab_t* tab, const char* name) {
    if (has_symbol(tab, name)) return;
    symtab_entry* entry = (symtab_entry*)malloc(sizeof(symtab_entry));
    entry->name = strdup(name);
    entry->next = tab->head;
    tab->head = entry;
}

int has_symbol(symtab_t* tab, const char* name) {
    for (symtab_entry* e = tab->head; e; e = e->next) {
        if (strcmp(e->name, name) == 0) return 1;
    }
    return 0;
}

void print_symbol_table(symtab_t* tab) {
    printf("Symbol Table:\n");
    for (symtab_entry* e = tab->head; e; e = e->next) {
        printf("  %s\n", e->name);
    }
}

void free_symtab(symtab_t* tab) {
    symtab_entry* e = tab->head;
    while (e) {
        symtab_entry* next = e->next;
        free(e->name);
        free(e);
        e = next;
    }
    free(tab);
} 