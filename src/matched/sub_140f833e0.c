// sub_140f833e0 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f833e0` quando o ctor lanca): [rbp+0x98], sizeof=0x58
struct S_140f833e0 { char b[0x58]; S_140f833e0(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f833e0(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f833e0); u(p0); }
