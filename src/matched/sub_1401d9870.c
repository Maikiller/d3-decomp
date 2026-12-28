extern char *g_1416f5250;

void sub_1401d9870(char *p, int index, unsigned delay)
{
    ((unsigned *)(p + 0xde58))[index] = delay + *(unsigned *)(g_1416f5250 + 0x54);
}
