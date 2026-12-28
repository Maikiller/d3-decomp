void G(void *p);
struct T { char p[0x20]; void (*fn)(void *); };
void sub_1401e6b10(char *self)
{
    G(self);
    struct T *t = *(struct T **)(self + 8);
    if (t && t->fn)
        t->fn(self + 0x30);
}
