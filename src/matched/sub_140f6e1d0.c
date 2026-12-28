// sub_140f6e1d0 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f6e1d0` quando o ctor lanca): [rbp+0x88], sizeof=0x350
struct S_140f6e1d0 { char b[0x350]; S_140f6e1d0(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f6e1d0(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f6e1d0); u(p0); }
