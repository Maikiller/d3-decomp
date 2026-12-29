typedef unsigned __int64 Size;
unsigned char sub_140d8af20(void *, Size);

void sub_140d8aef0(char *p, Size n) {
    if (n <= *(Size *)(p + 0x18) || sub_140d8af20(p, n))
        *(Size *)(p + 0x28) = n;
}
