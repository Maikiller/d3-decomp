bool sub_140be8bf0(void *);
void sub_140be8150(void *, void *);

void sub_140be89e0(void ***p)
{
    if (sub_140be8bf0(*p)) {
        sub_140be8150(**p, *p);
        *p = 0;
    }
}
