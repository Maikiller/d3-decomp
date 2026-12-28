// sub_140f61c00 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f61c00` quando o ctor lanca): [rbp+0x90], sizeof=0x3098
struct S_140f61c00 { char b[0x3098]; S_140f61c00(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f61c00() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f61c00); }
