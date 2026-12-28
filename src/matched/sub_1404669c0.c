typedef void (*Callback)(void);
extern Callback *sub_1403373f0(void);
extern void sub_140467580(void);
extern void sub_140113190(void);

Callback **sub_1404669c0(Callback **p)
{
    *p = sub_1403373f0();
    (*p)[0] = sub_140467580;
    (*p)[1] = sub_140113190;
    return p;
}
