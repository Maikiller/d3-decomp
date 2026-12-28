extern void (*g_14140ee88)(void *);
void sub_140edade0(void **p) {
    if (p[0]) {
        g_14140ee88(p[0]);
        p[0] = 0;
    }
    if (p[1]) {
        g_14140ee88(p[1]);
        p[1] = 0;
    }
}
