void sub_140e55300(void *);
void sub_140e54170(void *, int);

void sub_140e551d0(char *p, int n)
{
    sub_140e55300(p);
    --*(int *)(p + 0x48);
    sub_140e54170(p, n);
}
