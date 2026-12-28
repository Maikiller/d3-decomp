// sub_140f61c00 (32 bytes) flags: /O2 /TP /GS- /EHsc
// EH unwind funclet (operator delete for `new S_140f61c00` when the ctor throws): [rbp+0x90], sizeof=0x3098
struct S_140f61c00 { char b[0x3098]; S_140f61c00(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f61c00() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f61c00); }
