typedef void (*Callback)(void);
extern Callback *sub_140324ab0(void);
extern void sub_140324d40(void);
extern void sub_140325730(void);

Callback **sub_140324970(Callback **p)
{
    *p = sub_140324ab0();
    (*p)[0] = sub_140324d40;
    (*p)[1] = sub_140325730;
    return p;
}
