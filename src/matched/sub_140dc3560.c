struct N{char leaf; struct N*r; struct N*l;}; int f(struct N*n,int d){ if(n->leaf && d>0) return f(n->r,d-1)+f(n->l,d-1); return 1; }
