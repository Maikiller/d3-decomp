// sub_140b7e050 (31 bytes) flags: /O2 /TP /GS- /EHsc
void g(void*);
struct G { char* p; bool f; };
void sub_140b7e050(G* x) noexcept { if (x->f) g(x->p+0xd0); }
