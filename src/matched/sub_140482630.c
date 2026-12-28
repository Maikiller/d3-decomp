typedef void (*Callback)(void);
extern Callback *sub_140482700(void);
extern void sub_1404829a0(void);
extern void sub_140482d80(void);

Callback **sub_140482630(Callback **p)
{
    *p = sub_140482700();
    (*p)[0] = sub_1404829a0;
    (*p)[1] = sub_140482d80;
    return p;
}
