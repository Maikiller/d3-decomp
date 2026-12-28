typedef struct { void *a, *b; } Pair;
extern Pair *sub_140b1eeb0(void *, Pair *, void *);
extern void sub_140b1efc0(void *, Pair, void *);
void sub_140b1edd0(char *p, void *a, void *b) {
    Pair tmp;
    sub_140b1efc0(p, *sub_140b1eeb0(p + 0x8, &tmp, a), b);
}
