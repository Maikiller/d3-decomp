extern void sub_1401aa350(void *);
extern void sub_1401a8e00(void *);
struct E { char p[0x10]; void *a; void *b; char q[0x10]; };
struct O { char p[0x198]; struct E *arr; };
void sub_1401b65e0(struct O *o) {
    int i;
    for (i = 0; i < 2; i++) {
        struct E *e = o->arr;
        sub_1401aa350(e[i].b);
        sub_1401a8e00(e[i].a);
    }
}
