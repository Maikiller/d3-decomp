// sub_140be9ca0 (30 bytes) flags: /O2 /GS- /TP
struct X { void* sub_140be9ef0(void*); };
X* sub_140b7ff40(void*);
void* f(void* a,void* b){ X& x=*sub_140b7ff40(a); return x.sub_140be9ef0(b); }
