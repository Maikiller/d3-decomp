struct Str { char b[0x20]; ~Str(); void* get(); };
struct E { int v; char p[0x14]; };
struct A { char p[0x30]; };
struct B { char p[0x18]; A a[2]; };
struct O { int id; char p[0x94]; E e[2]; char q[0xd0]; B* b; };
extern "C" int sub_1401b87a0(A*, E*);
extern "C" int sub_140170f40(int, int, int);
Str sub_1406e1270(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char*, int, void*);
extern "C" const char unk_140fd7f70[];
extern "C" void sub_1401b88a0(O* o)
{
    unsigned int total = 0;
    for (int i = 0; i < 2; i++) {
        A* a = o->b->a;
        E* e = &o->e[i];
        if (e->v) {
            total += sub_1401b87a0(&a[i], e);
            if (total >= 0x100000 && sub_140170f40(2, 3, 0)) {
                sub_140170df0(2, 3, 0, unk_140fd7f70, total, sub_1406e1270(9, o->id, 0).get());
            }
        }
    }
}
