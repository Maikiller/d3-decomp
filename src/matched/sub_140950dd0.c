extern void *sub_140952fd0(void);
extern void *sub_140932c20(void);
void sub_140950dd0(char *p)
{
    *(void **)(p + 0x18) = sub_140952fd0();
    *(void **)(p + 0x20) = sub_140932c20();
}
