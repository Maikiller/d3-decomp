// sub_140f705a0 (32 bytes) flags: /O2 /TP /GS- /EHsc
// funclet de unwind EH (operator delete de `new S_140f705a0` quando o ctor lanca): [rbp+0xb0], sizeof=0x38
struct S_140f705a0 { char b[0x38]; S_140f705a0(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f705a0() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f705a0); }
