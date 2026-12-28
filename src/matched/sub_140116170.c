typedef struct { char b[0x60]; } S;
void i(S*);
void a(S*,void*,int);
void b(S*,void*);
void f(void *o, void *d, int n){ S s; i(&s); a(&s,d,n); b(&s,o); }
