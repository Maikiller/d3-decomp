struct T { virtual void v0(int f); };
struct M { char pad[0x6640]; T **arr; unsigned __int64 n; };
extern M *qword_14166f010;
extern char byte_141561cd0[];
extern int sub_14019cd20(void *p);
extern void *sub_140197f00(void *p);
extern void sub_14050a5d0(void *p);

void sub_140323390(void)
{
    unsigned int i;
    if (!qword_14166f010)
        return;
    if (sub_14019cd20(byte_141561cd0))
        sub_14050a5d0(sub_140197f00(byte_141561cd0));
    M *g = qword_14166f010;
    for (i = 0; i < g->n; i++) {
        T *t = g->arr[i];
        if (t) {
            t->v0(5);
            g = qword_14166f010;
        }
        g->arr[i] = 0;
    }
    g->n = 0;
}
