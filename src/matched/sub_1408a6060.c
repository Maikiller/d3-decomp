struct Buf { char d[0xc0]; };
struct H { unsigned __int64 a, b; };
struct Node { char pad[0x58]; Node *next; };
extern void sub_1408a5e10(int, const char *, int, void **);
extern void sub_140ad1840(void (*fn)(int, const char *, int, void **));
extern void *sub_1401757a0(int size, int a, int b, int c);
extern void sub_1408c22d0(void *p);
extern void sub_1404e4f00(void);
extern char *g_1416f64d8;
extern Node *g_14146f1d0;
extern void **sub_140188d10(Node *o, int i);
extern void sub_140189820(void *p);
extern int sub_1408a6e00(int id, void **obj, int *x, void *tmp);
extern void sub_140189640(void *b, void *obj, int f);
extern int sub_140170f40(int cat, int lvl, int c);
extern void sub_140170df0(int cat, int lvl, int c, const char *fmt, ...);
void sub_1408a6060(void)
{
    int err;
    int id;
    Node *o;
    sub_140ad1840(sub_1408a5e10);
    g_1416f64d8 = (char *)sub_1401757a0(0x28, 4, 0, 1);
    sub_1408c22d0(g_1416f64d8);
    sub_1404e4f00();
    for (o = g_14146f1d0; o; o = o->next) {
        int i = 0;
        void **p;
        for (p = sub_140188d10(o, i); *p; p = sub_140188d10(o, ++i))
            sub_140189820(p);
    }
    err = 0;
    for (id = 1; id < 0x231; ++id) {
        if (id != 0xa1 && (unsigned)(id - 0xf9) > 1) {
            H tmp;
            void *obj = 0;
            int x = 0;
            sub_1408a6e00(id, &obj, &x, &tmp);
            if (obj) {
                Buf b;
                sub_140189640(&b, obj, 0);
                typedef void (*F)(void *, Buf *, int *);
                (*(F *)(*(char **)obj + 0x120))(obj, &b, &err);
            }
        }
    }
    if (sub_140170f40(2, 3, 0))
        sub_140170df0(2, 3, 0, "Errors %d", err);
    *(int *)(g_1416f64d8 + 0x24) = err;
}
