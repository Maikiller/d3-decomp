typedef struct O O;
typedef void (*F)(O *, void*);
struct O { F *vt; };
typedef struct { char pad[0x60]; O *o; } A;
void* sub_14017a460(A *);
void sub_14017aca0(A *a)
{
    O *o = a->o;
    F fn = o->vt[2];
    fn(o, sub_14017a460(a));
}
