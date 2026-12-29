extern int sub_140c63b20(void **);
extern void sub_140c429b0(void *, void *);
int sub_140c63ae0(void *p,void *context)
{
    void *arg;
    int status = sub_140c63b20(&arg);
    if (!status) sub_140c429b0(p,arg);
    return status;
}
