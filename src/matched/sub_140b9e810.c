extern void *memset(void *, int, unsigned __int64);
typedef struct { __int64 a, b; } Entry;
extern void sub_140b9e9b0(void *, unsigned);
void sub_140b9e810(char *p) {
    unsigned *count = (unsigned *)(p + 0x10);
    if (*count == *(unsigned *)(p + 0x14))
        sub_140b9e9b0(p, *count + 1);
    Entry *slot = *(Entry **)(p + 0x8) + *count;
    memset(slot, 0, 0x10);
    ++*count;
}
