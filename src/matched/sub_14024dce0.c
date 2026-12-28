extern char *g_1416f5250;
typedef struct { int a, b; } P;
char *sub_14024f5f0(void *, int);
int sub_14024dce0(int id, P *out)
{
    char *p = sub_14024f5f0(*(void **)(g_1416f5250 + 0xa10), id);
    P t;
    if (!p) return 0;
    t.a = *(int *)(p + 0x6b4);
    t.b = *(int *)(p + 0x6b8);
    *out = t;
    return 1;
}
