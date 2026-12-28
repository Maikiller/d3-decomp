typedef struct { __int64 a, b; } Pair;
extern int sub_140535d60(void *, int, Pair, int, void *);

int sub_1405349c0(char *p, int n, void *context) {
    return sub_140535d60(*(void **)p, *(int *)(p + 0x8), *(Pair *)(p + 0x10), n, context);
}
