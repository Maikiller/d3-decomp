extern void sub_1407faf30(void*,void*);
extern void sub_14046f5a0(void*);
extern void sub_14046f410(void*);

void sub_14046cf00(void *p, void *q, int n)
{
    sub_1407faf30(p,q);
    *(int *)((char *)p + 0x64) = n;
    sub_14046f5a0(p);
    sub_14046f410(p);
}
