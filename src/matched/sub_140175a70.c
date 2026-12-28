typedef unsigned __int64 size_t;
__declspec(dllimport) void *malloc(size_t);
void sub_140175490(void *, size_t);
void *sub_140180530(void *, void *, size_t, int, void *);
void sub_140180c20(void *, int, int);
typedef struct { char p[0x58]; void *h; } S;
S *g_14146dd08;
void *g_14146dcf8, *g_14146dd00, *g_14146dce8;

void sub_140175a70(void)
{
    g_14146dd08 = (S *)malloc(0x68);
    sub_140175490(g_14146dd08, 0x68);
    g_14146dcf8 = malloc(0x198);
    g_14146dd00 = malloc(0x38000000);
    g_14146dce8 = sub_140180530(g_14146dcf8, g_14146dd00, 0x38000000, 8, 0);
    sub_140180c20(g_14146dce8, 0x4000000, 0x800);
    g_14146dd08->h = g_14146dce8;
}
