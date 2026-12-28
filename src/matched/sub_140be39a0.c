typedef struct { __int64 a, b; } Pair;
extern void sub_140be2dc0(int *, int *, __int64, Pair);

void sub_140be39a0(int *first, int *last, Pair *p) {
    sub_140be2dc0(first, last, last - first, *p);
}
