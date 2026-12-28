typedef struct O O;
typedef void (*F)(O *, unsigned char);
struct O { F *vt; };
typedef struct { char pad[0x60]; O *o; } A;
unsigned char sub_14017a420(A *);
void sub_14017ac40(A *a)
{
    O *o = a->o;
    F fn = o->vt[2];
    fn(o, sub_14017a420(a));
}
