extern char g_1414a0d40;
extern int sub_14019cd20(char *);
extern void ***sub_140197c20(char *);

void sub_140275e60(int value)
{
    if (sub_14019cd20(&g_1414a0d40)) {
        void ***p = sub_140197c20(&g_1414a0d40);
        ((void (*)(void *, int))(*p)[9])(p, value);
    }
}
