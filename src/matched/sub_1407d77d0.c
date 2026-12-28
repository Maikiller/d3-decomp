typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_140ebde80(float*, void*, void*); float sub_1407d7650(float, int); extern char g_x[];
void sub_1407d77d0(char *p)
{
    float v[4];
    sub_140ebde80(v, p+0x30, g_x);
    *(float*)(p+0x24) = v[2];
    *(float*)(p+0x28) = v[1];
    *(float*)(p+0x2c) = sub_1407d7650(v[0], 2);
}
