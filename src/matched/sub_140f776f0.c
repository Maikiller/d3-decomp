// sub_140f776f0 (32 bytes) flags: /O2 /TP /GS- /EHsc
// EH unwind funclet (operator delete for `new S_140f776f0` when the ctor throws): [rbp+0x80], sizeof=0x98
struct S_140f776f0 { char b[0x98]; S_140f776f0(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f776f0() { g(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f776f0); }
