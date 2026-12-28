typedef void (*Callback)(void);
extern Callback *sub_14043cc10(void);
extern void sub_14043ccb0(void);
extern void sub_14043d380(void);

Callback **sub_14043cbd0(Callback **p)
{
    *p = sub_14043cc10();
    (*p)[0] = sub_14043ccb0;
    (*p)[1] = sub_14043d380;
    return p;
}
