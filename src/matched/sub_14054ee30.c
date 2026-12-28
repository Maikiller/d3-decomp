typedef void (*Callback)(void);
extern Callback *sub_14054ee70(void);
extern void sub_14054eee0(void);
extern void sub_140113190(void);

Callback **sub_14054ee30(Callback **p)
{
    *p = sub_14054ee70();
    (*p)[0] = sub_14054eee0;
    (*p)[1] = sub_140113190;
    return p;
}
