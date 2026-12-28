typedef struct Obj Obj;
struct Vt { void *f0; void *f1; unsigned short (*f2)(Obj *); };
struct Obj { struct Vt *vt; };
void sub_140187160(Obj *o, unsigned char *p)
{
    *(unsigned short *)(p + 0x4c) = o->vt->f2(o) << 3;
    if (*(unsigned int *)(p + 0x30) & 0x80)
        *(unsigned short *)(p + 0x4c) = 0x10;
}
