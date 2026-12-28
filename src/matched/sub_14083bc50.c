extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern "C" unsigned long g_141707b10;
void *sub_140175460(unsigned long long);
struct X {
    X();
    char p[0xf0];
    void *operator new(unsigned long long n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" char *sub_14083bc50()
{
    char *t = (char *)TlsGetValue(g_141707b10);
    X *x = *(X **)(t + 0x10);
    if (!x)
        *(X **)(t + 0x10) = x = new X;
    return (char *)x + 0x90;
}
