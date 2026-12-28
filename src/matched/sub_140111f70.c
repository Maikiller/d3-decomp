void sub_1401119c0(void *);
void sub_140175470(void *, unsigned long long);
char sub_140111f70(void *p)
{
    if (p) {
        sub_1401119c0(p);
        sub_140175470(p, 0x68);
    }
    return 1;
}
