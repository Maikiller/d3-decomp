typedef struct { void *p; int a, b; float f; int c[4]; int pad; } E;
extern int dword_1416f02f0;
extern E *qword_1416f02f8;
char *sub_140197d90(void *x);
void sub_14037a5f0(E *e, float f, int n);
static __forceinline void init(E *e, char *o, float f)
{
    int a = *(int*)(o+0xa64);
    e->f = f;
    e->a = a;
    e->b = *(int*)(o+0xa60);
    e->c[0] = *(int*)(o+0x498);
    e->c[1] = *(int*)(o+0x49c);
    e->c[2] = *(int*)(o+0x4a0);
    e->c[3] = *(int*)(o+0x4a4);
}
void sub_1405d9530(void *x, float f)
{
    int i = dword_1416f02f0;
    if (i < 0x80) {
        E *e;
        dword_1416f02f0 = i + 1;
        e = &qword_1416f02f8[i];
        if (e) {
            char *o = sub_140197d90(x);
            init(e, o, f);
            sub_14037a5f0(e, f, 10);
        }
    }
}
