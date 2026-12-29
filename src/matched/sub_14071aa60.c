extern bool sub_140887620(void *);
bool sub_14071aa60(char *p)
{
    char *a = *(char **)(p + 8);
    if (sub_140887620(p)) return *(bool *)(a + 0x58);
    return *(void **)(a + 8) != 0;
}
