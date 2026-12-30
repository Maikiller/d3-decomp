extern void (*g_140fc2240)(void *);
struct State { void *a, *b; int count; };
void sub_140d5b130(struct State *p) {
    if (p->a) g_140fc2240(p->a);
    if (p->b) g_140fc2240(p->b);
    p->a = 0;
    p->b = 0;
    p->count = 0;
}
