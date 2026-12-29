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
extern Message *g_141809ba0;
extern char * sub_1407839c0(int, void *, void *);
extern char * sub_14072d460(int, __int64, void *);
extern char * sub_14072d4e0(int, __int64, void *);
extern char * sub_140b046f0(void *, void *);
char * sub_1409d9320(Message *p, char *out) {
    if (p->flags & 1)
        out = sub_1407839c0(1, p->child ? p->child : g_141809ba0->child, out);
    if (has(p->flags, 1))
        out = sub_14072d460(2, p->first, out);
    if (has(p->flags, 2))
        out = sub_14072d4e0(3, p->second, out);
    if (p->unknown && *(void **)(p->unknown + 8))
        return sub_140b046f0(&p->unknown, out);
    return out;
}
