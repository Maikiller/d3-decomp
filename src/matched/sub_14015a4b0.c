typedef __int64 s64;
void g(void*,void*,char*,int,void*,void*,s64);
void f(void *a, void *b, int c, void *d){ char s[16]="123456789012345"; g(a,b,s,c,d,0,-1); }
