extern void sub_140d9fa60(void *);
extern void sub_140da0fe0(void *, void *);

void sub_140da0350(char *p)
{
    sub_140d9fa60(p);
    sub_140da0fe0(p, *(void **)(p + 0x10));
}
