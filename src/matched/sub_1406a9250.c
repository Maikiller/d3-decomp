typedef void (*Callback)(void);
extern Callback *sub_1406a9530(void);
extern void sub_1406aba70(void);
extern void sub_140113190(void);

Callback **sub_1406a9250(Callback **p)
{
    *p = sub_1406a9530();
    (*p)[0] = sub_1406aba70;
    (*p)[1] = sub_140113190;
    return p;
}
