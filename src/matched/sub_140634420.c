typedef void (*Callback)(void);
extern Callback *sub_1402e3b60(void);
extern void sub_140635870(void);
extern void sub_140113190(void);

Callback **sub_140634420(Callback **p)
{
    *p = sub_1402e3b60();
    (*p)[0] = sub_140635870;
    (*p)[1] = sub_140113190;
    return p;
}
