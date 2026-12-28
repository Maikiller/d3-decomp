extern void **sub_1401757a0(int, int, int, int);

void sub_140218650(void **p, void *q)
{
    void **slot = (void **)p[0xa7];
    if (!slot) {
        slot = sub_1401757a0(64, 4, 0, 1);
        p[0xa7] = slot;
    }
    slot[4] = q;
}
