typedef struct { float x, y, z; } V;
typedef struct { int a; int b, c; V v; char p[0xcc - 0x18]; int cc; char q[0x110 - 0xd0]; } E;
typedef struct { char p[0xa4]; int id; char p1[8]; void *b0; } Obj;
extern char *g_6f5250;
extern float f_72f4d0(void *a, int k);
extern int f_72f740(void *a, int k);
extern int f_4c63f0(int a, void *b, int c, float d, int e);
extern void f_8f8af0(E *e, V *v, Obj *o);
int f(void *unused, int p2, int p3, void *p4, Obj *o, V *v)
{
    int id = f_4c63f0(o->id, p4, 0, f_72f4d0(o->b0, 0x88000), 0);
    if (id != -1) {
        E *e = *(E **)(*(char **)(g_6f5250 + 0xa70) + 0x120) + (unsigned short)id;
        e->b = p3;
        e->c = p2;
        e->v = *v;
        f_8f8af0(e, v, o);
        e->cc = f_72f740(o->b0, 0x80100);
    }
    return id;
}
