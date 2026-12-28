typedef unsigned __int64 u64;
typedef struct { void *a; char *b; } S;
void g(S*,u64,u64);
char *f(S *s,u64 n,u64 c){ g(s,n,c); return s->b+n; }
