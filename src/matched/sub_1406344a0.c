typedef void (*Callback)(void);
extern Callback *sub_140634960(void);
extern void sub_140635890(void);
extern void sub_1402c14c0(void);

Callback **sub_1406344a0(Callback **p)
{
    *p = sub_140634960();
    (*p)[0] = sub_140635890;
    (*p)[1] = sub_1402c14c0;
    return p;
}
