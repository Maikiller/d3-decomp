struct N{char u; N*l; N*r;};
int f(N*n){if(!n->u) return 0; int a=f(n->l); int b=f(n->r); if(b<a) a=b; return a+1;}
