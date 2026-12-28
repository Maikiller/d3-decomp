typedef struct Object Object;
struct Object { void (**vtable)(Object *); };
void sub_14016e4f0(Object **p, Object *q)
{
    if (q) q->vtable[1](q);
    if (p[3]) p[3]->vtable[2](p[3]);
    p[3] = q;
}
