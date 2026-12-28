struct IF { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); };
#pragma code_seg(".aux")
struct P { IF *p; __forceinline ~P(){ p = 0; } };
#pragma code_seg()
void g(void *x, P s) { s.p->f(); }
