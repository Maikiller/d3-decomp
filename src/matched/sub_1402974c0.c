extern void * sub_1402971a0(void *);
extern void * sub_14017dce0(void *);
extern void sub_1406f2bc0(void *, void *);
extern void sub_140201660(void *);

void * sub_1402974c0(char *self, char *src)
{
    void *p = sub_1402971a0(self);
    sub_1406f2bc0(sub_14017dce0(src), p);
    (*(void (***)(void *, int))p)[9](p, 1);
    sub_140201660(p);
    return p;
}
