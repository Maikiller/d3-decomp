typedef struct { int low, high; } Pair;
extern char *sub_14166ef38;

Pair *f(Pair *out)
{
    if (sub_14166ef38)
        *out = *(Pair *)(sub_14166ef38 + 0xc0);
    else
        out->high = 0;
    return out;
}
