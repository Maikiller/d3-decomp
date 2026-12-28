// sub_140f66b80 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f66b80` quando o ctor lanca): [rbp+0xb0], sizeof=0x3098
struct S_140f66b80 { char b[0x3098]; S_140f66b80(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f66b80() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f66b80); }
