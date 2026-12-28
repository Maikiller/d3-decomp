// EH unwind funclet (operator delete for `new S_140f822f0` when the ctor throws): [rbp+0x50], sizeof=0x108
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f822f0 (.text$x), not the parent
struct S_140f822f0 { char b[0x108]; S_140f822f0(); };
void g7(long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f822f0() { g7(0,0,0,0,0,0,0); u2(new S_140f822f0); }
