struct I { virtual void a(); virtual void b(); virtual void Release(); };
void sub_140175470(void *, unsigned __int64);
struct T { I *e[16]; char p0[0x40]; I *a; void *p1; I *b; void *p2; I *c; void *p3; };
void f(void *u, T **pp)
{
    T *t = *pp;
    for (int i = 0; i < 16; i++) t->e[i]->Release();
    t->a->Release(); t->b->Release(); t->c->Release();
    sub_140175470(t, 0xf0);
}
