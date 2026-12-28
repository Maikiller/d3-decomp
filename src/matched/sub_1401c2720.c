extern "C" char* f1401c4cc0(void);
extern "C" int* f14073f020(int a);
struct W { char p[0x20]; char* w; };
extern "C" W* f14036fb10(void);
struct D { void* vt; void (*fn)(); };
extern "C" bool f140113ef0(void* out, void* b);
extern "C" void* f140fce128[], *f140fe6800[];
extern "C" void f1401c5580(void);
extern "C" void f1401c55a0(void);
struct R { void* fn; void** vt; };
extern "C" void sub_1401c2720(int k)
{
    char* a = f1401c4cc0();
    if (!a) return;
    int* b = f14073f020(k);
    if (!b) return;
    *(int*)(a + 0xb350) = b[1];
    char* o = *(char**)(f14036fb10()->w + 0x68);
    void (*fn)(void*, void*, R*) = *(void(**)(void*, void*, R*))(*(char**)o + 0x70);
    char tmp[1];
    R r;
    if (f140113ef0(tmp, o)) { r.fn = 0; r.vt = f140fce128; }
    else { r.fn = f1401c5580; r.vt = f140fe6800; }
    fn(o, (char*)b + 0xb148, &r);
}
