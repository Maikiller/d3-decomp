extern void *sub_1409da6b0(void);
extern void *sub_1409da470(void);
void sub_1409cf710(char *p)
{
    *(void **)(p + 0x18) = sub_1409da6b0();
    *(void **)(p + 0x40) = sub_1409da470();
}
