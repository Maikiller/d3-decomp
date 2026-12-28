void *g(void*);
void h(void*);
void sub_1401ed370(char *p)
{
    *(unsigned*)(p + 0x4d0) &= ~1u;
    h(g(p));
}
