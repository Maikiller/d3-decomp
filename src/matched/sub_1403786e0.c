struct N{void*vt; N*prev; N*next;};
extern void*V[]; extern N*G;
void f(N*p){p->vt=V; if(p->prev) p->prev->next=p->next; if(p->next) p->next->prev=p->prev; else G=p->prev;}
