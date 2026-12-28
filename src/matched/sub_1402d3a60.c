struct T { virtual void v0(int f); };
struct M { char pad[0x38]; T **arr; unsigned __int64 n; };
extern M *qword_14166ef38;
extern char byte_1415ab680[];
extern int sub_14019cd20(void *p);
extern void *sub_140197f00(void *p);
extern void sub_14050a5d0(void *p);
extern void sub_140540b90(T *t);

void sub_1402d3a60(void)
{
    unsigned int i;
    if (!qword_14166ef38)
        return;
    if (sub_14019cd20(byte_1415ab680))
        sub_14050a5d0(sub_140197f00(byte_1415ab680));
    for (i = 0; i < qword_14166ef38->n; i++) {
        T *t = qword_14166ef38->arr[i];
        sub_140540b90(t);
        if (t)
            t->v0(5);
    }
    qword_14166ef38->n = 0;
}
