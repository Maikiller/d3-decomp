// sub_1401aed00 (30 bytes) flags: /O2 /GS- /TP
struct X { void* sub_1401aeca0(int); };
X* sub_1401ab790(int);
void* f(int a,int b){ X& x=*sub_1401ab790(b); return x.sub_1401aeca0(a); }
