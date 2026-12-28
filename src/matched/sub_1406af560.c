extern void sub_1406b6280(void *p);
extern void sub_1406b63e0(void *p, int *v);

void sub_1406af560(char *p)
{
    int v;
    sub_1406b6280(p + 0x180);
    v = 0x1a;
    sub_1406b63e0(p + 0x1a0, &v);
}
