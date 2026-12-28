typedef struct Interface Interface;
typedef struct {
    void *a, *b;
    void (*call)(Interface *, int *);
} Table;
struct Interface { Table *vt; };
typedef struct { char data[0x10]; Interface *obj; } Owner;
void sub_140b9f3b0(Owner *p, int x) {
    if (p->obj) p->obj->vt->call(p->obj, &x);
}
