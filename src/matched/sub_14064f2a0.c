int sub_140654ba0(void *, int, void *, unsigned char, int, void *);
int sub_14064f2a0(char *p, int n, void *arg)
{
    return sub_140654ba0(*(void **)p, *(int *)(p + 0x8), p + 0xc,
                         *(unsigned char *)(p + 0x18), n, arg);
}
