// EH unwind funclet (operator delete for `new S_140f92520` when the ctor throws): [rbp+0x90], sizeof=0x228
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f92520 (.text$x), not the parent
struct S_140f92520 { char b[0x228]; S_140f92520(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f92520() { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f92520); }
