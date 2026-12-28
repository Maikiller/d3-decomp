__declspec(noreturn) void sub_140c743c8(void *, int);

void sub_140d72a30(char *p, int n)
{
    *(int *)(p + 0x14) = n;
    sub_140c743c8(p + 0x20, 1);
}
