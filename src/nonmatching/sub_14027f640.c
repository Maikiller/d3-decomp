extern int sub_140353030(void);
extern void sub_140352fe0(void);
extern void * sub_140197e40(void);
extern void sub_140195980(void *);
extern char * sub_1401983c0(char *);
extern void * sub_1401ba3b0(void);
extern void sub_1402858d0(void *);
extern char g_1414e64f0;

void sub_14027f640(void)
{
    if (sub_140353030()) {
        sub_140352fe0();
        sub_140195980(sub_140197e40());
        if (sub_1401983c0(&g_1414e64f0)[24] & 4)
            sub_1402858d0(sub_1401ba3b0());
    }
}
