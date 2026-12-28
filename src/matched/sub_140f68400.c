// sub_140f68400 (32 bytes) flags: /O2 /TP /GS- /EHsc
// EH unwind funclet (operator delete for `new S_140f68400` when the ctor throws): [rbp+0xa0], sizeof=0x80
struct S_140f68400 { char b[0x80]; S_140f68400(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f68400() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f68400); }
