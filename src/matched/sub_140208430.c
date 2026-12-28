typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void onBegin(void);
extern void onEnd(void);

Callback **sub_140208430(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = onBegin;
    (*p)[1] = onEnd;
    return p;
}
