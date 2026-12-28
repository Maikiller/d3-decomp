typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p[0x1c]; int cur; int ret; } S;
int sub_140d64b30(S *v, int n) {
    if (n && v->ret + n > v->cur) return -131;
    v->ret += n;
    return 0;
}
