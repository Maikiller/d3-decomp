typedef struct Object Object;
struct Object { signed char (**vtable)(Object *); };
int sub_14017f820(Object ***p)
{
    Object *q = *p[1];
    return q->vtable[17](q);
}
