extern int g_140fe87c0[6];

int sub_1401de6a0(char *p, int key)
{
    int index = 0;
    for (int *it = g_140fe87c0;
    it < g_140fe87c0 + 6;
    ++it, ++index) {
        if (*it == key) {
            return (*(unsigned *)(p + 0xd9b0) >> index) & 1;
        }
    }
    return 0;
}
