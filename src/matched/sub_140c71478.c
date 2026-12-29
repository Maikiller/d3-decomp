extern void (*g_140fc1590)(void *);
extern void (*g_140fc19d8)(void *);
extern void *(*g_140fc17c8)(void);
extern void (*g_140fc1a48)(void *, unsigned);

void sub_140c71478(void *info) {
    g_140fc1590(0);
    g_140fc19d8(info);
    g_140fc1a48(g_140fc17c8(), 0xc0000409);
}
