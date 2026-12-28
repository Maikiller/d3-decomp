int F(int, int, int);
void H(int, int, int, const char*, ...);
extern char s[];
void f(void* x, void** a, void** b){ if (F(5, 3, 0)) H(5, 3, 0, s, *a, *b); }
