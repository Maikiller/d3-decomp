typedef void *Entry;
extern Entry *table;
void * f(int i) {
    Entry ptr = table[6LL * i + 0];
    if (ptr) return ptr;
    return table[0];
}
