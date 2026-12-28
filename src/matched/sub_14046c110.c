typedef void (*Callback)(void);
extern Callback *sub_140466c00(void);
extern void sub_14046c230(void);
extern void sub_140467b10(void);

Callback **sub_14046c110(Callback **p)
{
    *p = sub_140466c00();
    (*p)[0] = sub_14046c230;
    (*p)[1] = sub_140467b10;
    return p;
}
