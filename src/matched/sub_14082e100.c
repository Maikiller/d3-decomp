extern void sub_140120350(void *);
extern void sub_140113400(void *);
extern void sub_140111f40(void *);
void sub_14082e100(char *p)
{
    *(int *)(p+0x70) = 1;
    sub_140120350(p+0x78);
    sub_140113400(*(void **)(p+0x80));
    sub_140111f40(*(void **)(p+0x80));
}
