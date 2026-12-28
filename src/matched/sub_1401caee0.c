extern unsigned *sub_1401c9910(void);

int sub_1401caee0(void)
{
    return (*sub_1401c9910() >> 9) & 1;
}
