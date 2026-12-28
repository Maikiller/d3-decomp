extern unsigned *sub_1401c9910(void);

int sub_1401caf00(void)
{
    return (*sub_1401c9910() >> 10) & 1;
}
