struct N { int id; int pad; void* x; N* next; };
void* F(int); int G(void*); void H(void*);
void f(N** l){
  N* n = *l;
  while (n){
    int id = n->id; n = n->next;
    void* p = F(id);
    if (p && G(p)) H(p);
  }
}
