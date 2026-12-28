void sub_140175470(void *);
void sub_1408c38d0(char *p)
{
    void **slot = (void **)(p + 0x10);
    if (*slot) {
        sub_140175470(*slot);
        *slot = 0;
    }
    *(unsigned *)(p + 0x4) &= 1;
}
