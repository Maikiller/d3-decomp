typedef struct {
    char *p;
    unsigned long long len;
} S;

extern S g_141404658;
extern void d_140fbcb60(void);
void f_140176e10(S *, int);
int atexit(void (*)(void));

void sub_1400de740(void)
{
    f_140176e10(&g_141404658, 4);
    *(int *)g_141404658.p = 0x61746144;
    g_141404658.p[4] = 0;
    g_141404658.len = 4;
    atexit(d_140fbcb60);
}
