static unsigned char has(unsigned value, unsigned bit) {
    return (value & (1u << bit)) != 0;
}
typedef struct Message {
    void *vtable;
    char *unknown;
    unsigned flags;
    void *child;
    __int64 first, second;
} Message;
extern Message *g_141809d80;
extern void sub_140af9460(int, void *, void *);
extern void sub_140af9630(int, __int64, void *);
extern void sub_140af93d0(int, __int64, void *);
extern void sub_140b04570(void *, void *);
void sub_1409df050(Message *p, void *out) {
    if (p->flags & 1)
        sub_140af9460(1, p->child ? p->child : g_141809d80->child, out);
    if (has(p->flags, 1))
        sub_140af9630(2, p->first, out);
    if (has(p->flags, 2))
        sub_140af93d0(3, p->second, out);
    if (p->unknown && *(void **)(p->unknown + 8))
        sub_140b04570(&p->unknown, out);
}
