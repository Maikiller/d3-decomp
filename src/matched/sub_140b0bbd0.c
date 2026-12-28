void *sub_140b179d0(void);
void *sub_140b17b20(void);
void sub_140b0bbd0(char *p)
{
    *(void **)(p + 0xc0) = sub_140b179d0();
    *(void **)(p + 0xc8) = sub_140b17b20();
}
