typedef void (*Callback)(void);
extern Callback *sub_1404826b0(void);
extern void sub_140482970(void);
extern void sub_1402c1490(void);

Callback **sub_140482470(Callback **p)
{
    *p = sub_1404826b0();
    (*p)[0] = sub_140482970;
    (*p)[1] = sub_1402c1490;
    return p;
}
