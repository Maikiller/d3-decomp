extern void sub_1401cd4a0(void *, void *, void *);
extern void sub_1401cda70(void *);
extern void sub_1401cdbb0(void *, void *);
extern void sub_1401cde10(void *, void *, void *);

void sub_1401cd7f0(void *p, void *q, void *r)
{
    sub_1401cd4a0(p, q, r);
    sub_1401cda70(p);
    sub_1401cdbb0(p, r);
    sub_1401cde10(p, q, r);
}
