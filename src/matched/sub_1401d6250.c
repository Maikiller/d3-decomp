typedef struct O { char p0[0x18]; void *q; struct O *next; } O;
int sub_1401d3b50(void*, int); int sub_1401d61f0(void*, int, void*);
extern void *g_1413e1fe0;
int sub_1401d6250(O *o, int a, void **out) {
    while (!sub_1401d3b50(o->q, a)) {
        o = o->next;
        if (!o) { *out = g_1413e1fe0; return 0; }
    }
    return sub_1401d61f0(o->q, a, out);
}
