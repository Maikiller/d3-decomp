void sub_140af70a0(void *);
void sub_140af72d0(void *, void *);

void sub_140af7370(void **p, void *q)
{
    if (*p)
        sub_140af70a0(p);
    sub_140af72d0(p, q);
}
