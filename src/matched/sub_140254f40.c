extern void sub_140120350(char *);
extern void sub_140113400(void *);
extern void sub_140111f40(void *);
extern char g_14162da60;
extern int g_14162da58;
extern void * g_14162d9d0;

void sub_140254f40(char *self)
{
    *(int *)(self + 0x95c) = 0;
    g_14162da58 = 1;
    sub_140120350(&g_14162da60);
    sub_140113400(g_14162d9d0);
    sub_140111f40(g_14162d9d0);
}
