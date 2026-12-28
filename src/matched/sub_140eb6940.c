extern void (*g_140fc1a10)(void *);
void sub_140eb6940(void **p) {
    if (p[0]) {
        g_140fc1a10(p[0]);
        p[0] = 0;
    }
    if (p[1]) {
        g_140fc1a10(p[1]);
        p[1] = 0;
    }
}
