extern int *g_1416c5c20;
extern char g_141564400;
extern int sub_14019cd20(void *);
typedef void (*Method)(void *, int);
extern Method **sub_140197f00(void *);

void sub_140442b10(void)
{
    if (g_1416c5c20 && *g_1416c5c20 != -1 && sub_14019cd20(&g_141564400)) {
        Method **obj = sub_140197f00(&g_141564400);
        (*obj)[0x130 / 8](obj, *g_1416c5c20);
    }
}
