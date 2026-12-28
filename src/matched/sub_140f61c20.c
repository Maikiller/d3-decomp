// sub_140f61c20 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f61c20` quando o ctor lanca): [rbp+0x90], sizeof=0x30a8
struct S_140f61c20 { char b[0x30a8]; S_140f61c20(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f61c20() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f61c20); }
