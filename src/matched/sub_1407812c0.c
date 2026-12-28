void operator delete(void *, unsigned __int64);
extern void sub_140780eb0(void *p);
struct M { char pad[0x80]; __forceinline ~M() { sub_140780eb0(this); } };
struct T { M m0, m1, m2, m3, m4, m5, m6, m7; };
struct B { char pad[8]; int flags; int pad2; void *p10; char pad3[0x160]; T *p178; };
extern void sub_1401756f0(void *p, int n);
extern void sub_1406fcb30(void *a, B *b);

void sub_1407812c0(void *a, B *b)
{
    delete b->p178;
    int f = b->flags;
    if (f & 4) {
        sub_1401756f0(b->p10, 0);
        b->p10 = 0;
    }
    sub_1406fcb30(a, b);
}
