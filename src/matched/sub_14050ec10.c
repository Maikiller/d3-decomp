typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
int sub_14022a020(void *o, int a, int b, int c);
void sub_14050cff0(void *o, int a, int b, int c);
void sub_14050ec10(char *o, int a, int b, int c)
{
    int r = sub_14022a020(o, a, b, c);
    sub_14050cff0(o, a, b, c);
    if (b != 0 || r != a) {
        switch (a) {
        case 1:
        case 2:
            *(int *)(*(char **)(o + 0x11b0) + 0xc08) = *(int *)(o + 0xcc4);
            *(int *)(*(char **)(o + 0x11b0) + 0xc0c) = *(int *)(o + 0xcc8);
            break;
        case 0:
        default:
            *(int *)(*(char **)(o + 0x11b0) + 0xc08) = *(int *)(o + 0xcbc);
            *(int *)(*(char **)(o + 0x11b0) + 0xc0c) = *(int *)(o + 0xcc0);
            break;
        }
    }
}
