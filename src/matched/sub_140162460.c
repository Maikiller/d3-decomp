typedef void *(*Entry)(void);
extern Entry *table;
void * f(int i) {
    Entry ptr = table[6LL * i + 1];
    if (ptr) return ptr();
    return table[1]();
}
