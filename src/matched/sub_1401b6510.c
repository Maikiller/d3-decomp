extern void sub_1401aa310(void *);
extern void sub_1401a8dc0(void *);
struct E { char p[0x10]; void *a; void *b; char q[0x10]; };
struct O { char p[0x198]; struct E *arr; };
void sub_1401b6510(struct O *o) {
    int i;
    for (i = 0; i < 2; i++) {
        struct E *e = o->arr;
        sub_1401aa310(e[i].b);
        sub_1401a8dc0(e[i].a);
    }
}
