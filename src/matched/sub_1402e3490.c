typedef void (*Callback)(void);
extern Callback *sub_1402e3a90(void);
extern void sub_1402e3d20(void);
extern void sub_1402ae5e0(void);

Callback **sub_1402e3490(Callback **p)
{
    *p = sub_1402e3a90();
    (*p)[0] = sub_1402e3d20;
    (*p)[1] = sub_1402ae5e0;
    return p;
}
