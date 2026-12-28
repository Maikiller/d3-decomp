extern char * sub_14025ef30(void);
extern void sub_1401204a0(char *);
extern void sub_1408330c0(void);
extern void sub_1401204b0(char *);

void sub_14025e440(void)
{
    char *p = sub_14025ef30();
    if (p) {
        char *lock = p + 0x98;
        sub_1401204a0(lock);
        if (++*(int *)(p + 0xc) == 1)
            sub_1408330c0();
        sub_1401204b0(lock);
    }
}
