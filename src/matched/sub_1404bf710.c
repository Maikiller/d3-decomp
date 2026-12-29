extern void* sub_1404c0a30(void*,void*);

int sub_1404bf710(void *p, void *q)
{
    void *obj = *(void * *)((char *)q + 0xaa0);
    if (!obj) return 0;
    return sub_1404c0a30(obj,p) != 0;
}
