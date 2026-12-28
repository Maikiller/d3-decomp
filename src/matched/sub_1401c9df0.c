extern char *g_1416f5250;
extern char *sub_1401c9910(void);
extern int sub_14071df50(void);

int sub_1401c9df0(void)
{
    return g_1416f5250 && *(void **)(g_1416f5250 + 0x7b0) && (*(int *)(sub_1401c9910() + 0x40) || sub_14071df50());
}
