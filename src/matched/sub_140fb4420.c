// EH unwind funclet (operator delete for `new S_140fb4420` when the ctor throws): [rbp+0xb8], sizeof=0x60
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140fb4420 (.text$x), not the parent
struct S_140fb4420 { char b[0x60]; S_140fb4420(); };
void g19(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb4420(long long p0) { g19(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb4420); u(p0); }
