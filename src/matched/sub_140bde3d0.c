extern void sub_140bde340(void *, void *, int, int);

void sub_140bde3d0(void * p, void * data, int n)
{
    sub_140bde340(p, data, n, (*(int *)((char *)p + 0x108)));
    (*(int *)((char *)p + 0x104)) += n;
    (*(int *)((char *)p + 0x108)) += n;
}
