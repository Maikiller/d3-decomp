typedef struct Obj { struct VT { void *p[9]; void (*f48)(struct Obj*, int); } *vt; } Obj;
extern char *g_1416f5250;
extern char *g_14167da50;
extern char g_1414ced90[];
void sub_1403fef60(int);
void sub_1403fe4f0(int);
void sub_1403ff080(int);
Obj *sub_1401983c0(void*);
void sub_1403fd580(char *o)
{
    Obj *x;
    *(int*)(g_14167da50 + 0x834) = *(int*)(g_1416f5250 + 0x54) + 0x3c;
    if (!*(int*)(o + 0xc)) sub_1403fef60(*(int*)(o + 0xc)); else sub_1403fe4f0(*(int*)(o + 0xc));
    *(int*)(g_14167da50 + 0x838) = 0;
    sub_1403ff080(*(int*)(o + 0xc));
    x = sub_1401983c0(g_1414ced90);
    x->vt->f48(x, 0);
}
