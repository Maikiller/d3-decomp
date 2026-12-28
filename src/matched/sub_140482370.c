typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_140482a10(void);
extern void sub_140113190(void);

Callback **sub_140482370(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_140482a10;
    (*p)[1] = sub_140113190;
    return p;
}
