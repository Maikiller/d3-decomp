typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
void sub_140d9ccd0(u8 *p, unsigned __int64 n)
{
    if (n >= 2) {
        n /= 2;
        do {
            u8 a = p[0];
            p[0] = p[1];
            p[1] = a;
            p += 2;
        } while (--n);
    }
}
