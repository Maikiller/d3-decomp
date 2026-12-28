extern void *memset(void *, int, unsigned __int64);
typedef struct { __int64 a, b; } Entry;
extern void sub_140b86830(void *, unsigned);
void sub_140bbd680(char *p) {
    unsigned *count = (unsigned *)(p + 0x10);
    if (*count == *(unsigned *)(p + 0x14))
        sub_140b86830(p, *count + 1);
    Entry *slot = *(Entry **)(p + 0x8) + *count;
    memset(slot, 0, 0x10);
    ++*count;
}
