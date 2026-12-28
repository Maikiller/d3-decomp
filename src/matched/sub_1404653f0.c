extern int sub_14019cd20(char *);
extern char * sub_1401983c0(char *);
extern void ** sub_14036fb10(void);
extern void sub_140372500(void *, char *);
extern char g_1415da120;

void sub_1404653f0(void)
{
    if (sub_14019cd20(&g_1415da120) && (sub_1401983c0(&g_1415da120)[24] & 4))
        sub_140372500(*sub_14036fb10(), &g_1415da120);
}
