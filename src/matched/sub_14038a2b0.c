__declspec(dllimport) void Imp(unsigned, __int64, int);
struct CS { void Lock(); void Unlock() throw(); };
#pragma code_seg(".text$y")
struct Guard { CS* c; __forceinline Guard(CS* x):c(x){ c->Lock(); } __forceinline ~Guard(){ c->Unlock(); } };
#pragma code_seg()
struct S { char pad[0x270]; int m; char pad1[4]; CS cs; char pad2[0x57]; unsigned h; void f(int v); };
void S::f(int v){
  Guard g(&cs);
  m = m > v ? m : v;
  Imp(h, v, m);
}
