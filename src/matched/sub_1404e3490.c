typedef struct V { float x, y, z; } V;
typedef struct Obj Obj;
struct VT { void *p0[7]; void (*f38)(Obj*); void *p1[2]; void (*f50)(Obj*, V*); void *p2[22]; void (*f108)(Obj*, V*, int, int, int); };
struct Obj { struct VT *vt; };
void sub_1404e3490(Obj *o, char *p)
{
    V v;
    o->vt->f50(o, &v);
    v.x = *(float*)(p + 0xc);
    v.y = *(float*)(p + 0x10);
    v.z = *(float*)(p + 0x14);
    o->vt->f108(o, &v, 0, 0, 1);
    o->vt->f38(o);
}
