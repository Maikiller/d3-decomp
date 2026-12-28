extern char *g_1416f5250;
void sub_140427050(int);
void sub_1405aa6c0(void*, int, int, float);
void sub_1405aa5f0(void*, int, float);
void sub_140426ce0(int a, int b, float c)
{
    char *p;
    sub_140427050(2);
    p = *(char**)(g_1416f5250 + 0xa68);
    if (p) {
        void *r = *(void**)(p + 0x48);
        if (a != -1) sub_1405aa6c0(r, a, b, c); else sub_1405aa5f0(r, b, c);
    }
}
