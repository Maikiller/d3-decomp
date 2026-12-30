extern char g_141482340[];
extern int sub_14019cd20(void *);
extern void *sub_1401983c0(void *);
extern void sub_14019c780(void *);
typedef void *(*Get)(void *);
void sub_140198950(void) {
    if (sub_14019cd20(g_141482340)) {
        void *p = sub_1401983c0(g_141482340);
        sub_14019c780((*(Get **)p)[2](p));
    }
}
