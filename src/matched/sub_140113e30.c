void g(void*); __declspec(noreturn) void t(void*,void*); extern char D[]; extern const char E[]; __declspec(noreturn) void u(const void*);
void f(void){void*b[3]; g(b); t(b,D);}
void f2(void){u(E);}
