extern void sub_140d70c60(void*,void**);

void sub_140d959f0(char *p)
{
    void **slot = (void **)(p+0x98);
    if (*slot) sub_140d70c60(*(void * *)((char *)p + 0x90),slot);
    (*(void (**)(void *))(p+0x30))(p);
}
