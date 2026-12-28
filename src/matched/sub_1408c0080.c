typedef struct { unsigned a; int b; unsigned c; } K;
void sub_14077c580(void *, unsigned, unsigned);
void *sub_1408c0080(void *out, K *k)
{
    if (k->b)
        sub_14077c580(out, k->c, k->a);
    else
        sub_14077c580(out, k->c, 0xffffffff);
    return out;
}
