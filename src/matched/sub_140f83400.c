// sub_140f83400 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f83400` quando o ctor lanca): [rbp+0x98], sizeof=0x198
struct S_140f83400 { char b[0x198]; S_140f83400(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f83400(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f83400); u(p0); }
