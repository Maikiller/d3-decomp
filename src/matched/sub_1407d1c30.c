char *sub_140778500(void);
char *sub_1407d2280(void);
void *sub_1407d2320(void);
void *sub_1407d22b0(void);
void sub_1407d1c30(void)
{
    char *p = sub_140778500();
    *(char **)(p + 0x50) = sub_1407d2280();
    *(char **)(p + 0x58) = sub_1407d2280();
    *(void **)(*(char **)(p + 0x58) + 0x8) = sub_1407d2320();
    **(void ***)(p + 0x58) = sub_1407d22b0();
}
