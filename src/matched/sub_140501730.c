typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_140501d50(void);
extern void sub_140113190(void);

Callback **sub_140501730(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_140501d50;
    (*p)[1] = sub_140113190;
    return p;
}
