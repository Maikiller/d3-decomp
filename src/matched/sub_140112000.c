typedef struct { int kind; int shift; } S;
unsigned int sub_140124520(void);
unsigned long long sub_140112000(S *s)
{
    unsigned long long r = 1;
    switch (s->kind) {
    case 0:
        r <<= s->shift;
        break;
    case 1:
        if (sub_140124520() >= 64) return ~0ULL;
        return (r << sub_140124520()) - 1;
    }
    return r;
}
