extern char sub_1415e1290;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_1402aba20(void)
{
    if (sub_14019cd20(&sub_1415e1290))
        return (sub_1401983c0(&sub_1415e1290)[24] >> 2) & 1;
    return 0;
}
