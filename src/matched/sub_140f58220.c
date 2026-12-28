// EH unwind funclet (operator delete for `new S_140f58220` when the ctor throws): [rbp+0x40], sizeof=0xb8
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f58220 (.text$x), not the parent
struct S_140f58220 { char b[0xb8]; S_140f58220(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f58220() { g5(0,0,0,0,0); u2(new S_140f58220); }
