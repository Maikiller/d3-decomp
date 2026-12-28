extern void *sub_14073ee90(void *);
extern void *sub_140743800(void *);

int sub_140743830(void *p)
{
    void *q = sub_14073ee90(p);
    if (q)
        return sub_140743800(q) != 0;
    return 0;
}
