typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_14043cca0(void);
extern void sub_140113190(void);

Callback **sub_14043cb50(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_14043cca0;
    (*p)[1] = sub_140113190;
    return p;
}
