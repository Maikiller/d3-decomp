typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { char p[0x118]; u32 f; } O; typedef struct { char p[0x220]; O* o; char q[0x10]; } E;
void sub_140394be0(void* a, char* p, int i) { E* e=&(*(E**)(p+0x20))[i]; e->o->f&=~1u; e->o->f&=~2u; }
