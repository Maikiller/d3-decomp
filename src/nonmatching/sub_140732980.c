typedef struct { char pad[0x30]; unsigned int f30; } C;
extern unsigned int *sub_140189840(C *c);
extern void sub_14072fdd0(void *p, char *s, unsigned int n);

void sub_140732980(void *a, void **b, C *c, char *d)
{
    char *s = d + *sub_140189840(c);
    if (*b)
        sub_14072fdd0(*b, s, c->f30);
}
