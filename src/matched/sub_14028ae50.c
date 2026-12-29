extern "C" void sub_1401ba4e0(void *, const void *, const void *);
struct Str {
    const char *p;
    char extra[8];
    __forceinline void set(const Str &o)
    {
        if (this != &o)
            sub_1401ba4e0(this, o.p, o.extra);
    }
};
extern "C" Str *sub_1401ba3b0();
struct E { int id; char d[0x3f30 - 4]; };
extern "C" E g_141646828[], g_14165e348[];
int sub_14028ae50(int id, Str *out)
{
    E *e = g_141646828;
    do {
        if (e->id == id) {
            out->set(*(Str *)((char *)e + 0x620));
            return 1;
        }
        ++e;
    } while ((__int64)e < (__int64)g_14165e348);
    out->set(*sub_1401ba3b0());
    return 0;
}
