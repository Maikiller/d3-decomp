extern void sub_1409f5d20(void *, int, const char *);

char sub_1409f4140(void *p)
{
    sub_1409f5d20(p, 1, "This does not allow client to initiate renegotiation.");
    return 0;
}
