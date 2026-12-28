typedef unsigned __int64 u64;
extern char *sub_140189840(char *, char *);
void sub_1406fa250(void *a, char *p, char *s)
{
    char *x = sub_140189840(p, s);
    char *y = sub_140189840(p, s);
    *(int *)y = 0;
    *(int *)(x + 4) = 0;
    *(u64 *)s = 0;
    if (p[0x30] & 2) {
        *(u64 *)(s + 0x10) = 0;
        *(int *)(s + 0x18) = 0;
        *(int *)(s + 0x1c) = 0x20201;
        *(u64 *)(s + 0x20) = 0;
        *(int *)(s + 0x28) = 0x600df00d;
        *(int *)(s + 8) = 0;
        *(volatile u64 *)s = 0;
    }
}
