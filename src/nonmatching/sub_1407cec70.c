extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long i);
extern "C" unsigned long g141707b10;
extern "C" char* f1401c4770(void* a, unsigned short b);
extern "C" void* f1407cee80(void);
extern "C" void f1401754a0(void* d, const void* s, unsigned __int64 n);
struct M {
    void* p;
    void clear();
    void set(const void* b) { clear(); p = f1407cee80(); f1401754a0(p, b, 0xc); }
};
struct Obj { char pad[0x298]; M m; };
extern "C" void sub_1407cec70(int a, const void* b)
{
    void** r = (void**)TlsGetValue(g141707b10);
    char* o = *(char**)*r;
    ((Obj*)f1401c4770(**(void***)(o + 0x198), (unsigned short)a))->m.set(b);
}
