typedef void (*Callback)(void);
extern Callback *sub_1404b2190(void);
extern void sub_1404b2370(void);
extern void sub_1404b3830(void);

Callback **sub_1404b2150(Callback **p)
{
    *p = sub_1404b2190();
    (*p)[0] = sub_1404b2370;
    (*p)[1] = sub_1404b3830;
    return p;
}
