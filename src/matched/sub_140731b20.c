struct O { char pad[8]; char s[0x18]; int f20; };
extern "C" char *sub_14017dce0(void *);
extern "C" int sub_140779c00(int, char *);
extern "C" int sub_140188d80(O *);
extern "C" int sub_140731b20(void *a, int *out, O *o)
{
    if (o->f20 == 6) {
        char *s = sub_14017dce0(o->s);
        *out = sub_140779c00(out[-1], s);
        return 1;
    }
    *out = sub_140188d80(o);
    return 1;
}
