typedef struct Obj { struct VT { void *p[9]; void (*f48)(struct Obj*, int); } *vt; char p[0x10]; unsigned char flags; } Obj;
extern int g_14169fc78;
extern char g_14169fc48[], g_14169fc58[], g_14169fc68[], g_1414da520[], g_1414dad60[];
void sub_1401754a0(void*, void*, int);
Obj *sub_1401983c0(void*);
void sub_1404153d0(void *a, void *b, void *c, int d)
{
    g_14169fc78 = d;
    sub_1401754a0(g_14169fc48, a, 0x10);
    sub_1401754a0(g_14169fc58, b, 0x10);
    sub_1401754a0(g_14169fc68, c, 0x10);
    if (sub_1401983c0(g_1414da520)->flags & 4) {
        Obj *o = sub_1401983c0(g_1414dad60);
        o->vt->f48(o, 1);
    }
}
