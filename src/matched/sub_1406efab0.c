extern "C" {
extern unsigned g_141707b10;
extern void *(*g_140fc18f0)(unsigned);
int sub_1406ecc40(void);
void sub_1406efab0(int v)
{
    if (sub_1406ecc40()) {
        char *p = *(char **)(**(char ***)g_140fc18f0(g_141707b10) + 0x1f8);
        if (p)
            *(int *)(p + 0x188) = v;
    }
}
}
