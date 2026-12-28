typedef void (*Callback)(void);
extern Callback *sub_140608b00(void);
extern void sub_140609610(void);
extern void sub_140614050(void);

Callback **sub_140607df0(Callback **p)
{
    *p = sub_140608b00();
    (*p)[0] = sub_140609610;
    (*p)[1] = sub_140614050;
    return p;
}
