extern char g_1415ece40[], g_1414a4f40[];
void sub_140197c70(void *);
char **sub_1401983c0(void *);
typedef void (*Fn)(void *, int);

void sub_140411bd0(void)
{
    sub_140197c70(g_1415ece40);
    char **p = sub_1401983c0(g_1414a4f40);
    (*(Fn *)(*p + 0x48))(p, 0);
}
