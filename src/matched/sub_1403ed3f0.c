typedef unsigned __int64 u64;
extern "C" void* sub_140175460(u64); extern "C" void sub_140175470(void*, u64);
struct sub_1403ed570{ char c[0x20]; sub_1403ed570(); void* operator new(u64 n){ return sub_140175460(n); } void operator delete(void* p, u64 n){ sub_140175470(p,n); } };
struct S{ sub_1403ed570* p; S(sub_1403ed570* q):p(q){} S(const S&); ~S(); };
S sub_1403ed3f0(){ return S(new sub_1403ed570); }
