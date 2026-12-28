typedef void (*Callback)(void);
extern Callback *sub_140664030(void);
extern void sub_1406888a0(void);
extern void sub_1403012c0(void);

Callback **sub_140687e00(Callback **p)
{
    *p = sub_140664030();
    (*p)[0] = sub_1406888a0;
    (*p)[1] = sub_1403012c0;
    return p;
}
