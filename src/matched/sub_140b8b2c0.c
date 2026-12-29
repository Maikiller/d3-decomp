struct Table {
    unsigned *heads;
    char *items;
    unsigned *next;
    char pad[0xc];
    unsigned count;
    unsigned capacity;
};
extern void sub_140b8bc30(Table *, unsigned);
char *sub_140b8b2c0(Table *t, unsigned bucket) {
    unsigned index = t->count;
    if (index == t->capacity)
        sub_140b8bc30(t, t->capacity * 2);
    t->next[index] = t->heads[bucket];
    t->heads[bucket] = index;
    ++t->count;
    return t->items + index * 0x38ULL;
}
