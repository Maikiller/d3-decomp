typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_140631270(void);
extern void sub_140113190(void);

Callback **sub_140631140(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_140631270;
    (*p)[1] = sub_140113190;
    return p;
}
