typedef void (*Callback)(void);
extern Callback *sub_1402ad700(void);
extern void sub_1402ada70(void);
extern void sub_1402ae5e0(void);

Callback **f(Callback **out)
{
    *out = sub_1402ad700();
    (*out)[0] = sub_1402ada70;
    (*out)[1] = sub_1402ae5e0;
    return out;
}
