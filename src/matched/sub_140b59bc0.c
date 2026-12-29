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
    Str sub_140b69590(void *, void *, int);
};
extern "C" void sub_140b5ee70(void *, const Str &);
void sub_140b59bc0(char *s)
{
    char *m = *(char **)s;
    sub_140b5ee70(m, ((F *)(m + 0x220))->sub_140b69590(s + 0x8, s + 0x30, *(int *)(s + 0x38)));
}
