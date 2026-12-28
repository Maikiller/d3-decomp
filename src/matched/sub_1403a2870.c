struct V4 { float v[4]; };
struct In { V4 a, b; float c, d; };
struct S { char p0[0xc]; int type; char p1[0x14]; V4 a, b; float c, d; int e, f; };
void F(void*, S*);
void f(char* o, const In* p, int e, int g){ S s; s.a = p->a; s.type = 1; s.b = p->b; s.e = e; s.f = g; s.c = p->c; s.d = p->d; F(o+0x2e78, &s); }
