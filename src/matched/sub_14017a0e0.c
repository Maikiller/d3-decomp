typedef struct I I; typedef struct { void *p0[8]; void *(*v8)(I *, void *, void *, void *); } T;
struct I { T *t; };
struct K { char pad[0x90]; void *p90; };
struct A { char pad0[8]; char f8[0x40]; struct K *p48; char pad1[0x10]; void *p60; char pad2[0x40]; void *pa8; };
void sub_14017a0e0(struct A *a, I *b)
{
    if (b) { void *(*f)(I *, void *, void *, void *) = b->t->v8; void *x = a->p48->p90; a->p60 = f(b, x, a->f8, a->pa8); }
}
