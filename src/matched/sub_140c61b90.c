extern int (*g_140fc2040)(void *, int, int, void *, int);

int sub_140c61b90(void *p, int value)
{
    return g_140fc2040(p, 0x29, 0x1b, &value, 0x4);
}
