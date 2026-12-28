typedef struct { char pad[0x10]; char a; char pad2[3]; int b; } E;
typedef struct { int pad[6]; int kind; int pad2; E *p; unsigned long long n; } S;
char sub_140521f10(S *s)
{
    unsigned int i;
    for (i = 0; i < s->n; i++) {
        if (s->p[i].b == 0)
            return 0;
    }
    return 1;
}
