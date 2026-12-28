typedef struct Object Object;
struct Object { int (**vtable)(Object *); };
int sub_14017f840(Object ***p)
{
    Object *q = *p[1];
    return q->vtable[16](q);
}
