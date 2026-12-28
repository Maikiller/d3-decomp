struct B { char pad[0x58]; void *p58; };
struct A { char pad[0x20]; B *p20; };
extern "C" char *sub_14017dce0(void *);
extern "C" int sub_140189a10(char *, void *);
extern "C" int sub_1406f9260(void *a, A *b, void *c, int *out)
{
    void *x = b->p20->p58;
    char *s = sub_14017dce0(c);
    *out = sub_140189a10(s, x);
    return 1;
}
