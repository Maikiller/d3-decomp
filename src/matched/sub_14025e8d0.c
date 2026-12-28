extern char * sub_14025ef30(void);
extern void sub_1401204a0(char *);
extern void sub_140833100(void);
extern void sub_1401204b0(char *);

void sub_14025e8d0(void)
{
    char *p = sub_14025ef30();
    if (p) {
        char *lock = p + 0x98;
        sub_1401204a0(lock);
        if (--*(int *)(p + 0xc) == 0)
            sub_140833100();
        sub_1401204b0(lock);
    }
}
