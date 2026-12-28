typedef void (*Callback)(void);
extern Callback *sub_140634b40(void);
extern void sub_1406358e0(void);
extern void sub_140638fd0(void);

Callback **sub_140634620(Callback **p)
{
    *p = sub_140634b40();
    (*p)[0] = sub_1406358e0;
    (*p)[1] = sub_140638fd0;
    return p;
}
