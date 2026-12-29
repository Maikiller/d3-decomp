bool sub_140887620(char *);
void sub_140886e70(char *);
void sub_14015a7b0(void *);

void sub_14071a450(char *p)
{
    char *q = *(char **)(p + 0x8);
    if (sub_140887620(p))
        sub_140886e70(q + 0x40);
    else
        sub_14015a7b0(*(void **)(q + 0x8));
}
