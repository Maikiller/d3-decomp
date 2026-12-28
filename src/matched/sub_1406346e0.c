typedef void (*Callback)(void);
extern Callback *sub_140634ca0(void);
extern void sub_1406357f0(void);
extern void sub_140639020(void);

Callback **sub_1406346e0(Callback **p)
{
    *p = sub_140634ca0();
    (*p)[0] = sub_1406357f0;
    (*p)[1] = sub_140639020;
    return p;
}
