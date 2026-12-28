extern char sub_141592870;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_1402f7270(void)
{
    if (sub_14019cd20(&sub_141592870))
        return (sub_1401983c0(&sub_141592870)[24] >> 2) & 1;
    return 0;
}
