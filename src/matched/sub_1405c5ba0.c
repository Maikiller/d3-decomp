extern void **sub_1401757a0(int, int, int, int);

void sub_1405c5ba0(char *p, void *q)
{
    void **slot = *(void ***)(p + 0x8);
    if (!slot) {
        slot = sub_1401757a0(0x28, 4, 0, 1);
        *(void ***)(p + 0x8) = slot;
    }
    *(void **)((char *)slot + 0x10) = q;
}
