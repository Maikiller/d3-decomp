// EH unwind funclet (operator delete for `new S_140f45220` when the ctor throws): [rbp+0x70], sizeof=0x18
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f45220 (.text$x), not the parent
struct S_140f45220 { char b[0x18]; S_140f45220(); };
void g11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f45220() { g11(0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f45220); }
