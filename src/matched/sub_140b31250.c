extern "C" void sub_140175be0(void *);
struct Str {
    char s[0x28];
    Str(const Str &);
    ~Str() { if (!(*(unsigned __int64 *)(s + 0x10) & 0x8000000000000000ui64)) sub_140175be0(*(void **)s); }
};
struct Src { Str sub_140b54760(int a, int b); };
extern "C" void sub_140b38f50(void *, const Str &);
extern "C" void sub_140b31250(void *x)
{
    char *o = *(char **)x;
    sub_140b38f50(o, ((Src *)(o + 0x588))->sub_140b54760(*(int *)((char *)x + 0x8), *(int *)((char *)x + 0xc)));
}
