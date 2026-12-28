extern char * sub_1401983c0(char *);
extern void sub_140292020(char *);
extern void sub_140292680(char *);
extern char g_1414e4a20;
extern char g_14166ea50;
extern char g_14166ec70;

void sub_140292ae0(void)
{
    if (sub_1401983c0(&g_1414e4a20)[24] & 4) {
        sub_140292020(&g_14166ea50);
        sub_140292020(&g_14166ec70);
        sub_140292680(&g_14166ea50);
    }
}
