extern void * sub_140197c40(void);
extern int sub_1406ed110(void);

void sub_140280bf0(void)
{
    void *p = sub_140197c40();
    (*(void (***)(void *, int))p)[9](p, !sub_1406ed110());
}
