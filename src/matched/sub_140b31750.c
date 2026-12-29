extern "C" void sub_140175be0(void *);
struct Str {
    char *p;
    unsigned __int64 n;
    unsigned __int64 cap;
    char d[0x10];
    ~Str()
    {
        if (!(cap & 0x8000000000000000ull))
            sub_140175be0(p);
    }
};
struct F {
    Str sub_140b537c0(void *, void *, int);
};
extern "C" void sub_140b38f50(void *, const Str &);
void sub_140b31750(char *s)
{
    char *m = *(char **)s;
    sub_140b38f50(m, ((F *)(m + 0x588))->sub_140b537c0(s + 0x8, s + 0x30, *(int *)(s + 0x58)));
}
