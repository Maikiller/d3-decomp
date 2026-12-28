extern char * sub_14025ef30(void);
extern void sub_1401204a0(char *);
extern void sub_140832dd0(void);
extern void sub_1401204b0(char *);

void sub_14025e490(void)
{
    char *p = sub_14025ef30();
    if (p) {
        char *lock = p + 0x98;
        sub_1401204a0(lock);
        if (++*(int *)(p + 8) == 1)
            sub_140832dd0();
        sub_1401204b0(lock);
    }
}
