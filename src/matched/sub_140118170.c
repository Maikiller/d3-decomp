typedef unsigned long long u64; void g(void*,void*,long long);
typedef struct{char*p;u64 n;}S;
char f(S*s,u64 off,void*d,u64 n){if(off+n<=s->n){g(d,s->p+off,(int)n); return 1;} return 0;}
