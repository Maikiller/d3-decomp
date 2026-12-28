struct S { char b[0x40]; S(); ~S(); };
int sub_140526ef0(void *, void *, S *);
void sub_140674860(void *, S *);
extern "C" int sub_14066f6b0(void *a, void *b, void *c)
{
    S s;
    if (sub_140526ef0(a, b, &s)) {
        sub_140674860(c, &s);
        return 1;
    }
    return 0;
}
