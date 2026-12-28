// sub_140f58680 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f58680` quando o ctor lanca): [rbp+0x88], sizeof=0x30
struct S_140f58680 { char b[0x30]; S_140f58680(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f58680(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f58680); u(p0); }
