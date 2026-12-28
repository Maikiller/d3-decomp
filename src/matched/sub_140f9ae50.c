// EH unwind funclet (operator delete for `new S_140f9ae50` when the ctor throws): [rbp+0x170], sizeof=0x118
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f9ae50 (.text$x), not the parent
struct S_140f9ae50 { char b[0x118]; S_140f9ae50(); };
void g43(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f9ae50() { g43(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f9ae50); }
