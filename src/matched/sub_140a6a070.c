typedef void (*Method)(void *);

void sub_140a6a070(char *p)
{
    Method ***slot = (Method ***)(p + 0x450);
    (**slot)[1](*slot);
    (**slot)[3](*slot);
}
