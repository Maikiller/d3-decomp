typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
extern "C" const char g_140fc6ead[];
struct Buf {
    void *data; u64 size; u64 cap; char sso[0x10];
    ~Buf() { if (!(cap & 0x8000000000000000ULL)) sub_140175be0(data); }
};
struct sub_14017b820 : Buf { sub_14017b820(const char *, int); };
struct sub_140a9ddc0 : Buf { sub_140a9ddc0(const sub_14017b820 &, int); };
extern "C" bool sub_140aa0160(const sub_140a9ddc0 &, void *, void *);
extern "C" bool sub_140a81320(void *self, void *a, void *b)
{
    sub_14017b820 s(g_140fc6ead, 0);
    return sub_140aa0160(sub_140a9ddc0(s, 0), a, b);
}
