struct B { char *sub_14017dce0(); int sub_14017dcd0(const char *); };
extern "C" char g_140fc6ead[];
extern "C" int sub_140189a10(const char *, void *);
static __forceinline int wr(void *t, const char *c) { return sub_140189a10(c, t); }
struct D { char pad[0x58]; void *f58; };
extern "C" int sub_140187a40(void *a, D *d, void *c, int *out, B *s)
{
    *out = wr(d->f58, s->sub_14017dce0());
    return s->sub_14017dcd0(g_140fc6ead) == 0;
}
