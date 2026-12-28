// sub_140f64170 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f64170` quando o ctor lanca): [rbp+0x88], sizeof=0xf8
struct S_140f64170 { char b[0xf8]; S_140f64170(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f64170(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f64170); u(p0); }
