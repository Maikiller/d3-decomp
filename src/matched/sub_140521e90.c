typedef struct { char pad[0x10]; char a; char pad2[3]; int b; } E;
typedef struct { int pad[6]; int kind; int pad2; E *p; unsigned long long n; } S;
char sub_140521e90(S *s)
{
    unsigned int i;
    E *e;
    if (s->kind == 1) {
        for (i = 0; i < s->n; i++) {
            e = &s->p[i];
            if (!e->b || !e->a)
                return 0;
        }
        return 1;
    }
    return 0;
}
