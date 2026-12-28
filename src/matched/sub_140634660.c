typedef void (*Callback)(void);
extern Callback *sub_140634ba0(void);
extern void sub_1406357e0(void);
extern void sub_140638ff0(void);

Callback **sub_140634660(Callback **p)
{
    *p = sub_140634ba0();
    (*p)[0] = sub_1406357e0;
    (*p)[1] = sub_140638ff0;
    return p;
}
