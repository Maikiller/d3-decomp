extern int sub_140214e20(void *);
extern unsigned char sub_140525e20(void *, void *);

int sub_140214dd0(char *p, void *q)
{
    return sub_140214e20(p) && sub_140525e20(p + 8, q);
}
