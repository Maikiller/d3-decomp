int F(void*); void G(void*,void*,int,int); void H(void*,void*,void*);
void f(void* c, void* a, int b, void* d, void* e){ int r=F(c); if(r==0||r==3){ G(c,a,1,b); H(c,d,e); } }
