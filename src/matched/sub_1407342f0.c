extern "C" int sub_140734220(int);
extern "C" void sub_14017dbf0(void *, const char *);
extern "C" const char *sub_14017dce0(void *);
extern "C" void sub_14017db80(void *);
struct K { int v; };
extern "C" K sub_140701fe0(int);
extern "C" int sub_1407011b0(K, const char *, void *);
struct Str { char d[0x20]; ~Str() { sub_14017db80(this); } Str(const Str &); };
extern "C" Str sub_140734770(int);
extern "C" int sub_1407342f0(int id, void *out)
{
    if (!sub_140734220(id)) {
        sub_14017dbf0(out, "[bad monster]");
        return 0;
    }
    Str t = sub_140734770(id);
    const char *s = sub_14017dce0(&t);
    return sub_1407011b0(sub_140701fe0(0x2d3), s, out);
}
