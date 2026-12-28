extern void sub_1401d7f30(void *);
extern void sub_140173530(void *);
extern void sub_14017fa50(void *, int);
extern void sub_140172f30(void *);

void sub_1401f47a0(char *p)
{
    sub_1401d7f30(p);
    sub_140173530(p + 0x48);
    sub_14017fa50(p + 16, 0);
    sub_140172f30(p + 32);
    *(void **)(p + 16) = 0;
}
