extern char sub_141672b40;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_14036b7b0(void)
{
    if (sub_14019cd20(&sub_141672b40))
        return (sub_1401983c0(&sub_141672b40)[24] >> 2) & 1;
    return 0;
}
