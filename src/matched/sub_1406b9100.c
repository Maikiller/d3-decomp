typedef struct { unsigned a, b; unsigned long long c; unsigned d; } K;
typedef struct { unsigned char p[0x18]; void *t; unsigned char q[8]; } E;
extern unsigned ga, gb, gd; extern unsigned long long gc; extern char *gdef;
E *sub_1406b9100(E *it, E *end)
{
    if (it == end) return it;
    {
    unsigned ka = ga, kd = gd; unsigned long long kc = gc; unsigned kb = gb;
    for (; it != end; ++it) {
        char *t = (char *)it->t;
        if (!t) t = *(char **)(gdef + 0x18);
        if (*(unsigned *)(t + 0x18) == ka && *(unsigned *)(t + 0x1c) == kb &&
            *(unsigned *)(t + 0x28) == kd && *(unsigned long long *)(t + 0x20) == kc)
            break;
    }
    }
    return it;
}
