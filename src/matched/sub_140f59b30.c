// sub_140f59b30 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f59b30` quando o ctor lanca): [rbp+0x88], sizeof=0x11d8
struct S_140f59b30 { char b[0x11d8]; S_140f59b30(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f59b30(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f59b30); u(p0); }
