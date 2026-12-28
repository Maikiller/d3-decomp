typedef struct { char p[0x18]; float m; } A;
extern int F(A*,void*,float*);
int f(A* a,void* b,float* p){ if(F(a,b,p)) return !(*p > a->m); return 0; }
