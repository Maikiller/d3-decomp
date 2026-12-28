int sub_140c3c8b0(void **, void *, void *);
void sub_140c429b0(void *, void *);
int sub_140c3b430(char *p, void *arg)
{
    void *out;
    int status = sub_140c3c8b0(&out, arg, *(void **)(p + 0x18));
    if (!status)
        sub_140c429b0(p, out);
    return status;
}
