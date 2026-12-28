// sub_140f6e130 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f6e130` quando o ctor lanca): [rbp+0x88], sizeof=0x1b0
struct S_140f6e130 { char b[0x1b0]; S_140f6e130(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f6e130(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f6e130); u(p0); }
