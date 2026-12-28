extern char g_14151c730;
extern int sub_14019cd20(char *);
extern void ***sub_140197c20(char *);

void sub_140275f10(int value)
{
    if (sub_14019cd20(&g_14151c730)) {
        void ***p = sub_140197c20(&g_14151c730);
        ((void (*)(void *, int))(*p)[9])(p, value);
    }
}
