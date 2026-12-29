extern void sub_140b7f9f0(void *, void *);
void sub_140ba3920(char *p)
{
    if (*(void **)(p+0xc0)) {
        sub_140b7f9f0(*(char **)(p+0x10)+0x928, *(void **)(p+0xc0));
        *(void **)(p+0xc0) = 0;
    }
}
