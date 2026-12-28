typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#define F(p,o) (*(float*)((char*)(p)+(o)))
void sub_140001040(char *p, float v)
{
    F(p,0xe0) = v;
}
