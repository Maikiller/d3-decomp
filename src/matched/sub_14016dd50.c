typedef struct Object Object;
struct Object { void (**vtable)(Object *, int); };
unsigned sub_14016dd50(Object *p)
{
    unsigned count = --((unsigned *)p)[13];
    if (!count) p->vtable[4](p, 1);
    return count;
}
