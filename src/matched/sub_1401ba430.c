typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
extern const char g_140fd8e44[], g_140fc7c70[];
struct Str {
    char x[0x18];
    Str();
    Str(Str &o);
    Str(const Str &o);
    ~Str();
    Str &Format(const char *f, ...);
    const char *c_str();
};
void sub_1401ba340(void *out, Str &s);
static __forceinline __declspec(code_seg(".text$zz")) Str &W(Str &s, const char *c, const char *n) { return s.Format(g_140fc7c70, n, c); }
struct Named { char h[8]; char name[1]; };
void sub_1401ba430(void *out, Named *a, const char *b)
{
    Str t(Str().Format(g_140fd8e44, b));
    sub_1401ba340(out, W(Str(), t.c_str(), a->name));
}
