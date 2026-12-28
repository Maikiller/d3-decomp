void sub_140402420(void *, void *, int);
void sub_140402770(void *, int);
void sub_140402800(void *p, int mode)
{
    void *tmp;
    sub_140402420(&tmp, p, 0);
    sub_140402770(&tmp, mode);
}
