typedef struct Object Object;
struct Object { void (**vtable)(Object *); };
int sub_14016de20(Object **p)
{
    if (p[12]) {
        p[12]->vtable[2](p[12]);
        p[12] = 0;
    }
    return 0;
}
