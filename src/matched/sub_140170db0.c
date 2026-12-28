// sub_140170db0 (30 bytes) flags: /O2 /GS- /TP
struct X { void* sub_14017bea0(void*); };
X* sub_1401710a0(void*);
void* f(void* a,void* b){ X& x=*sub_1401710a0(a); return x.sub_14017bea0(b); }
