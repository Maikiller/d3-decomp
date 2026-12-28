typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140d8f120(char *p, int v)
{
    *(int *)(*(char **)(p + 0x38) + 0x4a8) = (short)((u32)(v + 0x8000) >> 16);
}
