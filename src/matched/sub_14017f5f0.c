typedef struct Object Object;
struct Object { int (**vtable)(Object *); };
int sub_14017f5f0(Object ***p)
{
    Object *q = *p[1];
    return q->vtable[15](q);
}
