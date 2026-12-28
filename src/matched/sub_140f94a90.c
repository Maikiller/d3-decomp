// EH unwind funclet (operator delete for `new S_140f94a90` when the ctor throws): [rbp+0xf8], sizeof=0xe0
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f94a90 (.text$x), not the parent
struct S_140f94a90 { char b[0xe0]; S_140f94a90(); };
void g27(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f94a90(long long p0) { g27(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f94a90); u(p0); }
