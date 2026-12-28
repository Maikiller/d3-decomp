typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_14018a0c0(void*, u32);
void sub_140171830(int, const char*, int, int); __declspec(noreturn) void sub_140176250(int);
int sub_1407320e0(void *a, float *v, char *s, char *bs)
{
    if (*(short*)(s+0x4c) + *(u64*)(bs+0x18) > *(u64*)(bs+0x10)) return 0;
    if (*(u8*)(s+0x30) & 0x10) {
        if (!(*v >= *(float*)(s+0x20) && !(*v > *(float*)(s+0x28)))) {
            sub_140171830(0, "", 1968, 1);
            sub_140176250(1);
        }
    }
    sub_14018a0c0(bs, *(u32*)v);
    return 1;
}
