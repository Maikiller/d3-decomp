struct R { void run(void *a, void *b); __forceinline void call(void *a, void *b) { run(a, b); } };
struct X { R *get(); };
struct G { char pad[0x430]; X *x; };
extern G *sub_1405db520(void *a);

void sub_140662490(void *p, void *a, void *b)
{
    sub_1405db520(p)->x->get()->call(a, b);
}
