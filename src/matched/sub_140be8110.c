bool sub_140be5e20(char *);
void sub_140bf54e0(void *);

void sub_140be8110(char *p)
{
    if (sub_140be5e20(p)) {
        void *q = *(void **)(p + 0xb10);
        if (q)
            sub_140bf54e0(q);
    }
}
