extern void *sub_1409f7570(void *);
extern char sub_1409f7710(void *, void *);

bool sub_1409f76e0(void *p)
{
    void *context = sub_1409f7570(p);
    return sub_1409f7710(context, p) != 0;
}
