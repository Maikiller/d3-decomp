typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
float sub_140188d20(void *p)
{
    switch (*(int*)((char*)p+0x20)) {
    case 1: return (float)*(int*)p;
    case 2: return (float)*(u32*)p;
    case 3: return (float)*(i64*)p;
    case 4: return (float)*(u64*)p;
    }
    return *(float*)p;
}
