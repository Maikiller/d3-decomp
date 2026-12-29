static unsigned char has(unsigned bits, unsigned n) { return (bits & (1u << n)) != 0; }
extern void sub_140af9710(int,int,void*);
extern void sub_140af9630(int,void*,void*);
extern void sub_140b04570(void*,void*);

void sub_1407bbc70(char *p, void *out)
{
    unsigned *flags = (unsigned *)(p+0x10);
    if (*flags & 1) sub_140af9710(1,*(int *)((char *)p + 0x18),out);
    if (has(*flags, 1)) sub_140af9710(2,*(int *)((char *)p + 0x1c),out);
    if (has(*flags, 2)) sub_140af9630(3,*(void * *)((char *)p + 0x20),out);
    if (has(*flags, 3)) sub_140af9710(4,*(int *)((char *)p + 0x28),out);
    void *u = *(void * *)((char *)p + 0x8);
    if (u && *(void * *)((char *)u + 0x8)) sub_140b04570(p+8,out);
}
