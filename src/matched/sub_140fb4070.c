// EH unwind funclet (operator delete for `new S_140fb4070` when the ctor throws): [rbp+0x90], sizeof=0x60
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140fb4070 (.text$x), not the parent
struct S_140fb4070 { char b[0x60]; S_140fb4070(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb4070() { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb4070); }
