extern char g_14149f060;
extern unsigned char *sub_1401983c0(char *);

int sub_1402729f0(void)
{
    return (sub_1401983c0(&g_14149f060)[24] >> 2) & 1;
}
