// sub_140f503a0 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f503a0` quando o ctor lanca): [rbp+0x80], sizeof=0x670
struct S_140f503a0 { char b[0x670]; S_140f503a0(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f503a0() { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f503a0); }
