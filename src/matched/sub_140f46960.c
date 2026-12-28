// sub_140f46960 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f46960` quando o ctor lanca): [rbp+0x80], sizeof=0x40
struct S_140f46960 { char b[0x40]; S_140f46960(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f46960() { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f46960); }
