extern void sub_1402d04c0(void);
extern void **sub_14166ef20;
extern void sub_1402d0960(void *, int);
extern void *sub_14107a158;

void sub_1402d1040(void)
{
    sub_1402d04c0();
    sub_1402d0960(sub_14166ef20[0x65e8 / 8], 0);
    sub_14166ef20[0x65e8 / 8] = sub_14107a158;
}
