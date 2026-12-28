typedef unsigned __int64 u64;
typedef struct { void *x; void *o; } S;
char g(void*,void*,u64,void*,int);
void h(int,const char*);
extern const char str[];
int f(S *s, void *a, unsigned int n, void *d, int err){ if(g(s->o,a,n,d,0)) return 1; if(err) h(err,str); return 0; }
