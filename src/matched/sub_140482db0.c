extern void **sub_1401757a0(int, int, int, int);

void sub_140482db0(char *p, void *q)
{
    void **slot = *(void ***)(p + 0x538);
    if (!slot) {
        slot = sub_1401757a0(0x40, 4, 0, 1);
        *(void ***)(p + 0x538) = slot;
    }
    *(void **)((char *)slot + 0x38) = q;
}
