typedef void (*Callback)(void);
extern Callback *sub_140663ec0(void);
extern void sub_140665210(void);
extern void sub_14066ccf0(void);

Callback **sub_1406636e0(Callback **p)
{
    *p = sub_140663ec0();
    (*p)[0] = sub_140665210;
    (*p)[1] = sub_14066ccf0;
    return p;
}
