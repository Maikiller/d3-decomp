void sub_140521d80(char *s, char *o)
{
    *(int *)s = *(int *)(o + 0x18);
    if ((unsigned char)(*(unsigned int *)(o + 0x10) >> 1) & 1) {
        s[0x10] = o[0x1c];
        *(int *)(s + 0x14) = 1;
    } else {
        *(int *)(s + 0x14) = 0;
    }
}
