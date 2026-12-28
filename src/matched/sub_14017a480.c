extern "C" void sub_1401204a0(void*);
extern "C" void sub_1401204b0(void*);
extern "C" void sub_14017b820(void*, void*, void*);
#pragma section("zz", execute, read)
struct Lock { void* m; __declspec(code_seg("zz")) __forceinline Lock(void* x) : m(x) { sub_1401204a0(m); } __declspec(code_seg("zz")) __forceinline ~Lock() { sub_1401204b0(m); } };
struct S { char d[0x20]; __declspec(code_seg("zz")) __forceinline S(void *a, void *b) { sub_14017b820(this, a, b); } ~S(); };
struct C { char pad[0xa8]; void *a8; void *b0; char pad2[0x18]; char m[8]; S get(); };
S C::get()
{
    Lock l(m);
    return S(a8, b0);
}
