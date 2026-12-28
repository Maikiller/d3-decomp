typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_14048f3e0(void);
extern void sub_140113190(void);

Callback **sub_14048f350(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_14048f3e0;
    (*p)[1] = sub_140113190;
    return p;
}
