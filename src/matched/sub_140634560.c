typedef void (*Callback)(void);
extern Callback *sub_140634a30(void);
extern void sub_1406357d0(void);
extern void sub_140638f90(void);

Callback **sub_140634560(Callback **p)
{
    *p = sub_140634a30();
    (*p)[0] = sub_1406357d0;
    (*p)[1] = sub_140638f90;
    return p;
}
