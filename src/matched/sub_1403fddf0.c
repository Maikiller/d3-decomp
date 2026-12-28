typedef struct V2 { float x, y; } V2;
typedef struct S { char p[0x18]; int *data; int n; } S;
extern char g_1414cd4d0[];
char *sub_1401983c0(void*);
void sub_1403fdf00(int, void*, V2);
void sub_1403fddf0(S *s)
{
    if (s->n > 0) {
        char *x = sub_1401983c0(g_1414cd4d0);
        int *p = s->data, *end;
        V2 v;
        v.x = *(float*)(x + 0x504);
        v.y = *(float*)(x + 0x508);
        for (end = p + s->n; p != end; ++p)
            sub_1403fdf00(*p, g_1414cd4d0, v);
    }
}
