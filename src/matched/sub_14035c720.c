struct R { void *p; R(void *, void *); };
struct O;
int sub_1401ec070(O *, void *);
void **sub_1401ba3b0(void);
struct O { char p[0x18]; unsigned char f; char p2[0x17]; void *s; char t[1]; R sub_14035c720(void *c); };
R O::sub_14035c720(void *c)
{
    if ((f & 4) && sub_1401ec070(this, c))
        return R(s, t);
    void **q = sub_1401ba3b0();
    return R(*q, q + 1);
}
