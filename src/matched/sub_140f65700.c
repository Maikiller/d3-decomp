// EH unwind funclet (operator delete for `new S_140f65700` when the ctor throws): [rbp+0x60], sizeof=0xc70
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f65700 (.text$x), not the parent
struct S_140f65700 { char b[0xc70]; S_140f65700(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f65700() { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f65700); }
