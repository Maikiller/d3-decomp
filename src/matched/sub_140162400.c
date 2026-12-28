typedef void *Entry;
extern Entry *table;
void * f(int i) {
    Entry ptr = table[6LL * i + 5];
    if (ptr) return ptr;
    return table[5];
}
