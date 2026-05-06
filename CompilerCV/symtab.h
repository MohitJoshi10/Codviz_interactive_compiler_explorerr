#ifndef SYMTAB_H
#define SYMTAB_H

struct symtab_entry {
    char* name;
    struct symtab_entry* next;
};

typedef struct symtab_entry symtab_entry;

typedef struct {
    symtab_entry* head;
} symtab_t;

symtab_t* create_symtab();
void add_symbol(symtab_t* tab, const char* name);
int has_symbol(symtab_t* tab, const char* name);
void print_symbol_table(symtab_t* tab);
void free_symtab(symtab_t* tab);

#endif // SYMTAB_H 