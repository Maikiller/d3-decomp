struct R { int a; int b; };
struct O { char pad[0x20]; void *p20; };
extern "C" R *sub_140189840(void *, void **);
extern "C" void sub_1408d09e0(void *, int, void *, int, void *);
extern "C" char tbl_141119870[];
extern "C" int g_14111a640;
extern "C" void sub_1407313b0(void *a, O *o, void **c, void *x)
{
    R *r = sub_140189840(o->p20, c);
    sub_1408d09e0(*c, r->b, tbl_141119870, g_14111a640, x);
}
