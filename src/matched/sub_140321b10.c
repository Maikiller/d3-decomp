extern char sub_141563170;
extern int sub_14019cd20(void *);
extern unsigned char *sub_1401983c0(void *);

int sub_140321b10(void)
{
    if (sub_14019cd20(&sub_141563170))
        return (sub_1401983c0(&sub_141563170)[24] >> 2) & 1;
    return 0;
}
