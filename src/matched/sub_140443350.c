extern int *g_1416c5c28;
extern char g_141564820;
extern int sub_14019cd20(void *);
typedef void (*Method)(void *, int);
extern Method **sub_140197f00(void *);

void sub_140443350(void)
{
    if (g_1416c5c28 && *g_1416c5c28 != -1 && sub_14019cd20(&g_141564820)) {
        Method **obj = sub_140197f00(&g_141564820);
        (*obj)[0x130 / 8](obj, *g_1416c5c28);
    }
}
