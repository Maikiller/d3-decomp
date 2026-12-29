extern void sub_1409279c0(void *);
extern void sub_140927ac0(void *);
extern void sub_140927c60(void *);

void sub_140927630(void *p)
{
    void *obj = (*(void **)((char *)p + 0x8));
    (*(void (**)(void *, void *))((char *)*(void **)obj + 0x60))(obj, (*(void **)((char *)p + 0x18)));
    sub_1409279c0(p);
    sub_140927ac0(p);
    sub_140927c60(p);
}
