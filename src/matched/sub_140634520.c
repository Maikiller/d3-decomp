typedef void (*Callback)(void);
extern Callback *sub_1406349d0(void);
extern void sub_140635970(void);
extern void sub_140638f70(void);

Callback **sub_140634520(Callback **p)
{
    *p = sub_1406349d0();
    (*p)[0] = sub_140635970;
    (*p)[1] = sub_140638f70;
    return p;
}
