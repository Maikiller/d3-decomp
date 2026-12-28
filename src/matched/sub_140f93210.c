// EH unwind funclet (operator delete for `new S_140f93210` when the ctor throws): [rbp+0xc0], sizeof=0xd0
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f93210 (.text$x), not the parent
struct S_140f93210 { char b[0xd0]; S_140f93210(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f93210() { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f93210); }
