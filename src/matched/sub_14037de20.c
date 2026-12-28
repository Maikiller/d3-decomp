struct T { void *a, *b; };
struct T *G(void *s);
void F1(void);
void F2(void);
struct T **sub_14037de20(struct T **self)
{
    struct T *p = G(self);
    *self = p;
    p->a = (void *)F1;
    (*self)->b = (void *)F2;
    return self;
}
