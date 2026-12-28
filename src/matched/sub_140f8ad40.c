// EH unwind funclet (operator delete for `new S_140f8ad40` when the ctor throws): [rbp+0xb0], sizeof=0x90
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f8ad40 (.text$x), not the parent
struct S_140f8ad40 { char b[0x90]; S_140f8ad40(); };
void g19(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8ad40() { g19(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8ad40); }
