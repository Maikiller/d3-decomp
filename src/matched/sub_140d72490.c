typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140d72490(char *d, const u8 *s, u32 n)
{
    while (n > 1 && *s) {
        *d = *s;
        s++;
        d++;
        n--;
    }
    *d = 0;
    return *s != 0;
}
