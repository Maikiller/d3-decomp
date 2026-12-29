extern void sub_140ae2a20(void*,void*,void**);

void sub_140ae44d0(char *p, void *q)
{
    struct { void *data;
    int size;
    } pair;
    pair.data = *(void * *)((char *)q + 0x18);
    pair.size = *(int *)((char *)q + 0x10);
    sub_140ae2a20(p+0x80,&pair,&q);
}
