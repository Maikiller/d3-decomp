// EH unwind funclet (operator delete for `new S_140f9af30` when the ctor throws): [rbp+0x80], sizeof=0xa8
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f9af30 (.text$x), not the parent
struct S_140f9af30 { char b[0xa8]; S_140f9af30(); };
void g13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f9af30() { g13(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f9af30); }
