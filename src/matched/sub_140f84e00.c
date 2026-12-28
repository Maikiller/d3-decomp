// sub_140f84e00 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f84e00` quando o ctor lanca): [rbp+0x138], sizeof=0x28
struct S_140f84e00 { char b[0x28]; S_140f84e00(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f84e00(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f84e00); u(p0); }
