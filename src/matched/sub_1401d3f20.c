extern void *sub_1401757a0(int, int, int, int);
extern void sub_1401d4580(void *, void *);

void *sub_1401d3f20(void *p)
{
    void *block = sub_1401757a0(0x290, 4, 0, 0);
    sub_1401d4580(p, block);
    return block;
}
