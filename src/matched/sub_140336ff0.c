typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_140337650(void);
extern void sub_140113190(void);

Callback **sub_140336ff0(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_140337650;
    (*p)[1] = sub_140113190;
    return p;
}
