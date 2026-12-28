extern int sub_140134650(void *);
extern int sub_140136270(void *);
extern void sub_1401db370(void *, int);

void sub_1401da430(void *p, int id)
{
    if (sub_140134650(p) == 6 && sub_140136270(p) == id) sub_1401db370(p, 0);
}
