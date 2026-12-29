extern char *sub_1408c4ce0(void *);
bool sub_1407ee6c0(char *p)
{
    char *a = sub_1408c4ce0(*(void **)(p + 0xd8));
    return a && *(void **)(a + 0xa8);
}
