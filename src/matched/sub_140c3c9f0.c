extern void (*g_141414840)(void *);

void sub_140c3c9f0(void **p) {
    if (p[2] != p[1])
        g_141414840(p[2]);
    g_141414840(p[1]);
    p[1] = p[2] = 0;
}
