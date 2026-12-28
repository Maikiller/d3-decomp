typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_140b75f30(char *b, char *e)
{
    if (b != e)
        for (--e; b < e; ++b, --e) { char t = *b; *b = *e; *e = t; }
}
