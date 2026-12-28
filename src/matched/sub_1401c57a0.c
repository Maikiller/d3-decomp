extern char generator[];
unsigned sub_1401c0120(void *);
unsigned *F(unsigned *p)
{
    *p = sub_1401c0120(generator) % 0x7fffffff;
    if (!*p) *p = 1;
    return p;
}
