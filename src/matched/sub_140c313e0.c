extern void* sub_140c340a0(void*,void*);

int sub_140c313e0(char *p, void *q, void *value)
{
    void *obj = sub_140c340a0(p+0xe0,q);
    if (!obj) return 5;
    *(void * *)((char *)obj + 0x38) = value;
    return 0;
}
