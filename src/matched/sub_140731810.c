struct G { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int v6(); };
extern "C" G *g_1413e0398;
struct T { char pad[0x50]; int f50; };
struct O { char pad[0x20]; T *p20; };
extern "C" char *sub_14017dce0(void *);
extern "C" int sub_1407f2ae0(char *);
extern "C" int sub_140731810(void *a, O *o, void *c, int *out)
{
    if (o->p20->f50 != 0x2f) {
        *out = sub_1407f2ae0(sub_14017dce0(c));
        return 1;
    }
    return g_1413e0398->v6();
}
