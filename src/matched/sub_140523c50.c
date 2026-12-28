typedef struct { long long a; int b; } R;
R *sub_140523c50(char *s, R *r)
{
    if ((unsigned char)(*(unsigned int *)(s + 0x50) >> 10) & 1) {
        R t;
        t.a = *(long long *)(s + 0xb0);
        t.b = 1;
        *r = t;
        return r;
    }
    r->a = 0;
    r->b = 0;
    return r;
}
