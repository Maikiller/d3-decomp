typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
int sub_140d9aee0(u8 c) {
    return c <= 32 && (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == 0);
}
