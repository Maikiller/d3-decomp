extern char * sub_1401983c0(char *);
extern void sub_1401e1af0(char *, int);
extern void sub_140295db0(void *);
extern char g_141525160;
extern void * g_14166ee90;

void sub_140295900(void)
{
    if (sub_1401983c0(&g_141525160)[24] & 4) {
        sub_1401e1af0(&g_141525160, 0);
        sub_140295db0(g_14166ee90);
    }
}
