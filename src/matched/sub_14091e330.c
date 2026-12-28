typedef unsigned __int64 u64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct V { void **vt; } V;
int sub_14091e330(u8 *t)
{
    V *o = *(V**)(t+0x10);
    switch (((int (*)(V*))o->vt[1])(o)) {
    case 2: case 3: return 3;
    case 1: return 2;
    case 0: return 1;
    case -1: return 0;
    }
    return 0;
}
