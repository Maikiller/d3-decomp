extern void (*g_140fc10b8)(void *);
struct Buffer { void *data; int count; };
void sub_140eb79c0(struct Buffer *p) {
    if (p->data) {
        g_140fc10b8(p->data);
        p->data = 0;
    }
    p->count = 0;
}
