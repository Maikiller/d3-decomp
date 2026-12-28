extern void sub_14017dba0(void *, void *);
extern void sub_14020c0f0(void *, void *);

char *sub_14020c0b0(char *p, char *q)
{
    if (p != q) {
        sub_14017dba0(p, q);
        sub_14020c0f0(p + 24, q + 24);
    }
    return p;
}
