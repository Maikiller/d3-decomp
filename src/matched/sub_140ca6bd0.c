extern void F(char*,void*,int);
char* f(char* s,void* x,int n){ char* p=s; while(*p && n){ ++p; --n; } F(p,x,n); return s; }
