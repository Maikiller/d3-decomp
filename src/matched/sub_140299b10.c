extern int sub_14019cd20(char *);
extern void * sub_1401983c0(char *);
extern void sub_14029b000(void);
extern char g_1415f8e10;

void sub_140299b10(void)
{
    if (sub_14019cd20(&g_1415f8e10)) {
        void *p = sub_1401983c0(&g_1415f8e10);
        (*(void (***)(void *, int))p)[9](p, 0);
        sub_14029b000();
    }
}
