extern char *sub_1401c9910(void);
extern void sub_1401cd0e0(void);

void sub_1401cb290(void)
{
    *(int *)(sub_1401c9910() + 0x154) = 0;
    sub_1401cd0e0();
}
