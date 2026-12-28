char *sub_140773c40(void);
char *sub_1407d2280(void);
void *sub_1407d2320(void);
void *sub_1407d22b0(void);
void sub_1407d1be0(void)
{
    char *p = sub_140773c40();
    *(char **)(p + 0x198) = sub_1407d2280();
    *(char **)(p + 0x1a0) = sub_1407d2280();
    *(void **)(*(char **)(p + 0x1a0) + 0x8) = sub_1407d2320();
    **(void ***)(p + 0x1a0) = sub_1407d22b0();
}
