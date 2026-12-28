// sub_140f707c0 (32 bytes) flags: /O2 /TP /GS- /EHsc
// EH unwind funclet (operator delete for `new S_140f707c0` when the ctor throws): [rbp+0xe0], sizeof=0x318
struct S_140f707c0 { char b[0x318]; S_140f707c0(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f707c0() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f707c0); }
