typedef void (*Callback)(void);
extern Callback *sub_140324b20(void);
extern void sub_140324d30(void);
extern void sub_140325740(void);

Callback **sub_1403249f0(Callback **p)
{
    *p = sub_140324b20();
    (*p)[0] = sub_140324d30;
    (*p)[1] = sub_140325740;
    return p;
}
