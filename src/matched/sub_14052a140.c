extern void* sub_1404a01a0(void*);
extern void sub_140529e60(void*,void*,void*);

void sub_14052a140(void *p, void *q)
{
    sub_140529e60(p,q,sub_1404a01a0(*(void * *)((char *)p + 0x8)));
}
