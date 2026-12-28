typedef void (*Callback)(void);
extern Callback *sub_140430a40(void);
extern void sub_140430b60(void);
extern void sub_140113190(void);

Callback **sub_140430840(Callback **p)
{
    *p = sub_140430a40();
    (*p)[0] = sub_140430b60;
    (*p)[1] = sub_140113190;
    return p;
}
