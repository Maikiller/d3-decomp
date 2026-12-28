typedef void (*Callback)(void);
extern Callback *sub_140264470(void);
extern void sub_140545010(void);
extern void sub_140113190(void);

Callback **sub_140544fd0(Callback **p)
{
    *p = sub_140264470();
    (*p)[0] = sub_140545010;
    (*p)[1] = sub_140113190;
    return p;
}
