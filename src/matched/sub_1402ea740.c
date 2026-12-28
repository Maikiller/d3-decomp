struct T { virtual void v0(int f); };
struct M { char pad[0xc0]; T **arr; unsigned __int64 n; };
extern M *qword_14166ef80;
extern char byte_1415d8230[];
extern int sub_14019cd20(void *p);
extern void *sub_140197f00(void *p);
extern void sub_14050a5d0(void *p);

void sub_1402ea740(void)
{
    unsigned int i;
    if (!qword_14166ef80)
        return;
    M *g = qword_14166ef80;
    for (i = 0; i < g->n; i++) {
        T *t = g->arr[i];
        if (t) {
            t->v0(5);
            g = qword_14166ef80;
        }
        g->arr[i] = 0;
    }
    if (sub_14019cd20(byte_1415d8230)) {
        void *r = sub_140197f00(byte_1415d8230);
        qword_14166ef80->n = 0;
        sub_14050a5d0(r);
    }
}
