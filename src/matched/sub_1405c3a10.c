typedef void (*Callback)(void);
extern Callback *sub_14029bf30(void);
extern void sub_1405c3b60(void);
extern void sub_140113190(void);

Callback **sub_1405c3a10(Callback **p)
{
    *p = sub_14029bf30();
    (*p)[0] = sub_1405c3b60;
    (*p)[1] = sub_140113190;
    return p;
}
