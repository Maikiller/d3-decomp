extern "C" void sub_140b7f9b0(void *, void *);
extern "C" void sub_140113190(void *);
struct S { void *a, *b; char field; };
extern "C" void sub_140b7f7e0(S *p) noexcept { sub_140b7f9b0(p, p->b); sub_140113190(&p->field); }
