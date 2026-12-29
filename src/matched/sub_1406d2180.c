extern void* sub_1405db520(void);
extern void* sub_140116000(void*);

void sub_1406d2180(void)
{
    void *p = sub_140116000(sub_1405db520());
    void *q = *(void * *)((char *)p + 0x9f8);
    if (q) (*(void (***)(void *,int))q)[2](q,0x493e8);
}
