extern "C" void sub_140175be0(void *);
struct Str {
    char s[0x28];
    Str(const Str &);
    ~Str() { if (!(*(unsigned __int64 *)(s + 0x10) & 0x8000000000000000ui64)) sub_140175be0(*(void **)s); }
};
struct Src { Str sub_140b68da0(int a, int b); };
extern "C" void sub_140b5ee70(void *, const Str &);
extern "C" void sub_140b597b0(void *x)
{
    char *o = *(char **)x;
    sub_140b5ee70(o, ((Src *)(o + 0x220))->sub_140b68da0(*(int *)((char *)x + 0x8), *(int *)((char *)x + 0xc)));
}
