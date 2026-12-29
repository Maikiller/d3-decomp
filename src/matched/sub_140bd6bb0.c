typedef struct { void *a, *b, *c, *d; } Args;
typedef struct {
    char prefix[0x20];
    int (*apply)(void *, void *, Args *);
    void *context;
} Handler;

int sub_140bd6bb0(Handler **p, void *a, void *b, void *c, void *d) {
    Args args = {c, d, a, b};
    Handler *h = *p;
    return h->apply(h->context, p[1], &args);
}
