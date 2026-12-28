// sub_140f4a230 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f4a230` quando o ctor lanca): [rbp+0xa8], sizeof=0x18
struct S_140f4a230 { char b[0x18]; S_140f4a230(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f4a230(long long p0) { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f4a230); u(p0); }
