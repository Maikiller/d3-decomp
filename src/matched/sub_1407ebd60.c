struct O { char pad[0x448]; void *p448; void *p450; char pad2[4]; int i45c; };
extern "C" void sub_140113190(void *, O *);
extern "C" void sub_1401756f0(void *, int);
extern "C" void sub_1407ebd60(void *a, O *o)
{
    sub_140113190(a, o);
    o->i45c = -1;
    sub_1401756f0(o->p448, 0);
    o->p448 = 0;
    o->p450 = 0;
}
