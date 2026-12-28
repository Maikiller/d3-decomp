typedef void (*Callback)(void);
extern Callback *sub_140634960(void);
extern void sub_1406358a0(void);
extern void sub_1402c14c0(void);

Callback **sub_1406344e0(Callback **p)
{
    *p = sub_140634960();
    (*p)[0] = sub_1406358a0;
    (*p)[1] = sub_1402c14c0;
    return p;
}
