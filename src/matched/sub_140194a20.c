extern "C" int sub_14017d780(int);
extern "C" void *sub_1401748f0(void *, unsigned int);
struct A { void **data; int count; int pad; char heap[1]; };
struct O { int f0; char pad[0xc]; A a; };
extern "C" void sub_140194a20(O *o, int n)
{
    int v = sub_14017d780(n);
    A *a = &o->a;
    v = v < 2 ? 2 : v;
    a->count = v;
    a->data = (void **)sub_1401748f0(a->heap, v * 8);
    for (int i = 0; i < v; i++)
        a->data[i] = 0;
    o->f0 = o->a.count - 1;
}
