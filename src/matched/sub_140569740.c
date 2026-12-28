typedef void (*Callback)(void);
extern Callback *sub_140569c00(void);
extern void sub_14056a190(void);
extern void sub_14056ead0(void);

Callback **sub_140569740(Callback **p)
{
    *p = sub_140569c00();
    (*p)[0] = sub_14056a190;
    (*p)[1] = sub_14056ead0;
    return p;
}
