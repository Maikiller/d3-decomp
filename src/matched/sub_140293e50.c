extern char g_141521dd0;
extern unsigned char *sub_1401983c0(char *);
extern int sub_14019cd20(char *);

int sub_140293e50(void)
{
    if (!sub_14019cd20(&g_141521dd0))
        return 0;
    return (sub_1401983c0(&g_141521dd0)[24] >> 2) & 1;
}
