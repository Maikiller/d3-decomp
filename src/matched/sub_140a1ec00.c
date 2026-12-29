extern void sub_140a226d0(void *);
extern void (*g_14140ee88)(void *);
void sub_140a1ec00(char *p) {
    if (p) {
        if ((*p & 0x40) && *(void **)(p + 0x38))
            sub_140a226d0(*(void **)(p + 0x38));
        g_14140ee88(p);
    }
}
