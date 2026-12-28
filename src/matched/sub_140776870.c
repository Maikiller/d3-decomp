extern char *sub_140777810(void *);

int sub_140776870(char *p)
{
    if (!*(void **)(p + 0x290))
        return 0x11000;
    return *(int *)(sub_140777810(p) + 0xd0);
}
