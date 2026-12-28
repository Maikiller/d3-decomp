extern int g_140fe87c0[6];

void sub_1401df890(char *p, int key, int set)
{
    int index = 0;
    for (int *it = g_140fe87c0;
    it < g_140fe87c0 + 6;
    ++it, ++index) {
        if (*it == key) {
            unsigned mask = 1u << index;
            unsigned *bits = (unsigned *)(p + 0xd9b0);
            if (set) *bits |= mask;
            else *bits &= ~mask;
            return;
        }
    }
}
