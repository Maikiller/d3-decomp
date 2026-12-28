extern int F(int);
extern void* G(void);
extern void H(void*,int,int,int);
void f(int id){ if(id!=-1){ if(F(id)) H(G(),id,-1,0); } }
