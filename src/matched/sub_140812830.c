static unsigned char has(unsigned bits, unsigned n) { return (bits & (1u << n)) != 0; }
extern void* g_1417a3c58;
extern unsigned sub_140813200(void*);
extern unsigned sub_140af83c0(unsigned);
extern unsigned sub_140af8400(void*);
extern unsigned sub_140b01e10(void*);

unsigned sub_140812830(char *p)
{
    unsigned first = *(unsigned *)(p + 0x10);
    unsigned size = 0;
    if (first & 0xff) {
        if (has(first, 0)) {
            void *q = *(void * *)((char *)p + 0x18);
            if (!q) q = *(void * *)((char *)g_1417a3c58 + 0x18);
            unsigned n = sub_140813200(q);
            size += 1 + n + (n < 0x80 ? 1 : sub_140af83c0(n));
        }
        if (has(*(unsigned *)(p + 0x10), 1))
            size += 1 + sub_140af8400(*(void **)(p + 0x20));
        if (has(*(unsigned *)(p + 0x10), 2)) size += 2;
    }
    void *u = *(void * *)((char *)p + 0x8);
    if (u && *(void * *)((char *)u + 0x8)) size += sub_140b01e10(p+8);
    *(int *)((char *)p + 0x14) = size;
    return size;
}
