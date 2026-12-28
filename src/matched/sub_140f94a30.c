// EH unwind funclet (operator delete for `new S_140f94a30` when the ctor throws): [rbp+0xf8], sizeof=0x1d8
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f94a30 (.text$x), not the parent
struct S_140f94a30 { char b[0x1d8]; S_140f94a30(); };
void g27(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f94a30(long long p0) { g27(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f94a30); u(p0); }
