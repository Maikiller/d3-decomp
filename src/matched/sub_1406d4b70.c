typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_1406d4bb0(void);
extern void sub_140113190(void);

Callback **sub_1406d4b70(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_1406d4bb0;
    (*p)[1] = sub_140113190;
    return p;
}
