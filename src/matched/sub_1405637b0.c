typedef struct Obj { struct VT { void *p[9]; void (*f48)(struct Obj*, int); } *vt; char p[0x46c]; int f474; } Obj;
typedef struct S { int a; unsigned b, c, d; } S;
extern S *g_1416c9480;
extern char g_141521170[], g_141521380[];
Obj *sub_140198140(void*);
Obj *sub_140197fe0(void*);
void sub_1401e80c0(Obj*, float);
void sub_1401e8b80(Obj*, int, float);
void sub_1405637b0(unsigned a)
{
    if (a) {
        S *s = g_1416c9480;
        unsigned v;
        Obj *o;
        s->b = a;
        v = (a - s->c) / 30;
        s->a = 1;
        s->d = v >= 1 ? v : 1;
        o = sub_140198140(g_141521170); o->vt->f48(o, 1);
        o = sub_140197fe0(g_141521380);
        o->f474 = 0;
        sub_1401e80c0(o, 0.0f);
        sub_1401e8b80(o, 0, 0.0f);
    }
}
