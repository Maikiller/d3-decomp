typedef struct { __int64 a, b; } Entry;
extern void sub_140bc2f00(char *, unsigned);
Entry *sub_140bc2350(char *p) {
    unsigned *count = (unsigned *)(p + 0x10);
    if (*count == (*(unsigned *)(p + 0x14) & 0x7fffffff))
        sub_140bc2f00(p, *count + 1);
    Entry *e = *(Entry **)(p + 0x8) + *count;
    e->a = 0;
    e->b = 0;
    ++*count;
    return e;
}
