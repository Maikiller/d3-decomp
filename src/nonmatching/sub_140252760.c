extern void sub_140175880(void *, int, __int64, int);

void sub_140252760(char *self, int count)
{
    sub_140175880(self, 0, count, 4);
}

unsigned pack_140252760(unsigned *p)
{
    return (p[0] << 30) | (p[2] << 24) | p[1];
}
