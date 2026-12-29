char *sub_140db15e0(char *);

void sub_140db17f0(char *p)
{
    if (!*(int *)(p + 0x28) && (*(int *)(p + 0x20) | *(int *)(p + 0x24))) {
        char *q = sub_140db15e0(p);
        *(int *)(q + 0x8) += *(int *)(p + 0x20);
        *(int *)(q + 0x4) += *(int *)(p + 0x24);
    }
}
