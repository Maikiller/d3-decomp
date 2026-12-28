typedef struct O O;
typedef void (*F)(O *, int);
struct O { F *vt; };
typedef struct { char pad[0x60]; O *o; } A;
int sub_14017a440(A *);
void sub_14017ac70(A *a)
{
    O *o = a->o;
    F fn = o->vt[2];
    fn(o, sub_14017a440(a));
}
