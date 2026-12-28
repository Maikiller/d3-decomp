// sub_140f47f80 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f47f80` quando o ctor lanca): [rbp+0xa0], sizeof=0x60
struct S_140f47f80 { char b[0x60]; S_140f47f80(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f47f80() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f47f80); }
