// sub_140f84e00 (32 bytes) flags: /O2 /TP /GS- /EHsc
// EH unwind funclet (operator delete for `new S_140f84e00` when the ctor throws): [rbp+0x138], sizeof=0x28
struct S_140f84e00 { char b[0x28]; S_140f84e00(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f84e00(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f84e00); u(p0); }
