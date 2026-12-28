typedef void (*Callback)(void);
extern Callback *sub_140664030(void);
extern void sub_140665280(void);
extern void sub_1403012c0(void);

Callback **sub_140663860(Callback **p)
{
    *p = sub_140664030();
    (*p)[0] = sub_140665280;
    (*p)[1] = sub_1403012c0;
    return p;
}
