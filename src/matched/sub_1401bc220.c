struct O { void *p0; void (*fn)(void *); char pad[8]; char d[1]; };
struct P { struct O *p; };
extern void sub_1401203a0(void *);
extern int sub_140120230(void *);
extern void sub_140175470(void *);
struct P *sub_1401bc220(struct P *a, struct P *b)
{
    if (a->p != b->p) {
        if (b->p) sub_1401203a0((char *)b->p + 0x10);
        if (a->p) {
            if (!sub_140120230((char *)a->p + 0x10)) {
                struct O *o = a->p;
                o->fn((char *)o + 0x18);
                sub_140175470(o);
            }
            a->p = 0;
        }
        a->p = b->p;
    }
    return a;
}
