void G(void*, void*);
int H(void*, void*);
int f(void*a, void*b){ G(a,b); return H(a,b)!=0; }
