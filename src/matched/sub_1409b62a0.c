extern void *sub_1409b3b70(void);
void sub_1409b62a0(char *p)
{
    *(void **)(p + 0x20) = sub_1409b3b70();
    *(void **)(p + 0x28) = sub_1409b3b70();
}
