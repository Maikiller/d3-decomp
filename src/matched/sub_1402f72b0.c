extern char sub_14159a640;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_1402f72b0(void)
{
    if (sub_14019cd20(&sub_14159a640))
        return (sub_1401983c0(&sub_14159a640)[24] >> 2) & 1;
    return 0;
}
