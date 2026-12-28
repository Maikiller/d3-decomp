typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void *sub_14017dce0(void*); void sub_14072ec10(void*, void*); void sub_14072e7a0(void*);
void sub_140171830(int, const char*, int, int); __declspec(noreturn) void sub_140176250(int);
int sub_140733060(void *a, void *o, char *v)
{
    int t = *(int*)(v+0x20);
    if (t != 0) {
        if (t != 6) {
            sub_140171830(0, "", 0xf17, 1);
            sub_140176250(1);
        }
        sub_14072ec10(o, sub_14017dce0(v+8));
        sub_14072e7a0(o);
    }
    return 1;
}
