// EH unwind funclet (operator delete for `new S_140fb4140` when the ctor throws): [rbp+0x90], sizeof=0x88
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140fb4140 (.text$x), not the parent
struct S_140fb4140 { char b[0x88]; S_140fb4140(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb4140() { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb4140); }
