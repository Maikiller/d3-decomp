struct S { char b[0x80]; };
__declspec(noreturn) void sub_1405aa4e0(void *, struct S *);
void sub_1405aa480(void *a)
{
    struct S s;
    sub_1405aa4e0(a, &s);
}
