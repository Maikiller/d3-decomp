extern void *sub_1409301f0(void);
void sub_140969180(char *p)
{
    *(void **)(p + 0x40) = sub_1409301f0();
    *(void **)(p + 0x48) = sub_1409301f0();
}
