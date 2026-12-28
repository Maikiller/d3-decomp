typedef struct { int a, b, c, d; } E;
E *sub_1404ccfd0(E *first, E *last, E *out)
{
    for (; first != last; ++first, ++out) {
        out->a = first->a;
        out->b = first->b;
        out->c = first->c;
        out->d = first->d;
    }
    return out;
}
