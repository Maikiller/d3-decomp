typedef struct { void (*f0)(void *); void (*f1)(void *, void *); } Vt;
typedef struct { Vt *vt; } O;
void sub_14010e120(char *s, void *p)
{
    O *o = *(O **)(s + 8);
    o->vt->f1(o, p);
}
