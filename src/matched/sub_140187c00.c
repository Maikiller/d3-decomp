struct O { char pad[0x68]; int (*fn)(char *); };
extern "C" char *sub_14017dce0(void *);
extern "C" int sub_14017dcd0(void *, const char *);
extern "C" int sub_140187c00(void *a, O *o, void *c, int *out, void *s)
{
    int (*f)(char *) = o->fn;
    *out = f(sub_14017dce0(s));
    return sub_14017dcd0(s, "x") == 0;
}
