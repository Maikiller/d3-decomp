typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_14037df20(void);
extern void sub_140113190(void);

Callback **sub_14037dd80(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_14037df20;
    (*p)[1] = sub_140113190;
    return p;
}
