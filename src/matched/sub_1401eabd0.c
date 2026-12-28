extern void sub_1401ead20(void *);

void sub_1401eabd0(char *p)
{
    *(void **)(p + 0x478) = 0;
    (*(void (***)(void *, int))p)[23](p, -1);
    sub_1401ead20(p);
}
