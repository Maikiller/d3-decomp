void* g(int,int,int,int);
int f(void* u, void** out, int n){ *out = g(n,4,0,0); return 1; }
