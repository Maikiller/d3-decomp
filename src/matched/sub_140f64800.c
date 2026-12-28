// sub_140f64800 (32 bytes) flags: /O2 /TP /GS- /EHsc
// EH unwind funclet (operator delete for `new S_140f64800` when the ctor throws): [rbp+0xa8], sizeof=0x188
struct S_140f64800 { char b[0x188]; S_140f64800(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f64800(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f64800); u(p0); }
