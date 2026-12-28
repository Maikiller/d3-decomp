typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { float v[4]; } F4;
#pragma pack(push,4)
typedef struct {
    int a; u64 b; int c[20];
    char m[0x28];
    int d[22];
} S;
typedef struct { char x[0x28]; } M;
#pragma pack(pop)
S *sub_14083b5d0(S *d, S *s)
{
    int i;
    d->a = s->a;
    d->b = s->b;
    *(int*)((char*)d+0xc) = *(int*)((char*)s+0xc);
    *(int*)((char*)d+0x10) = *(int*)((char*)s+0x10);
    *(int*)((char*)d+0x14) = *(int*)((char*)s+0x14);
    *(int*)((char*)d+0x18) = *(int*)((char*)s+0x18);
    *(int*)((char*)d+0x1c) = *(int*)((char*)s+0x1c);
    *(int*)((char*)d+0x20) = *(int*)((char*)s+0x20);
    *(int*)((char*)d+0x24) = *(int*)((char*)s+0x24);
    *(int*)((char*)d+0x28) = *(int*)((char*)s+0x28);
    *(int*)((char*)d+0x2c) = *(int*)((char*)s+0x2c);
    *(int*)((char*)d+0x30) = *(int*)((char*)s+0x30);
    *(int*)((char*)d+0x34) = *(int*)((char*)s+0x34);
    *(int*)((char*)d+0x38) = *(int*)((char*)s+0x38);
    *(int*)((char*)d+0x3c) = *(int*)((char*)s+0x3c);
    *(int*)((char*)d+0x40) = *(int*)((char*)s+0x40);
    *(int*)((char*)d+0x44) = *(int*)((char*)s+0x44);
    *(int*)((char*)d+0x48) = *(int*)((char*)s+0x48);
    *(int*)((char*)d+0x4c) = *(int*)((char*)s+0x4c);
    *(int*)((char*)d+0x50) = *(int*)((char*)s+0x50);
    *(int*)((char*)d+0x54) = *(int*)((char*)s+0x54);
    *(int*)((char*)d+0x58) = *(int*)((char*)s+0x58);
    *(M*)d->m = *(M*)s->m;
    *(int*)((char*)d+0x84) = *(int*)((char*)s+0x84);
    *(int*)((char*)d+0x88) = *(int*)((char*)s+0x88);
    *(int*)((char*)d+0x8c) = *(int*)((char*)s+0x8c);
    *(int*)((char*)d+0x90) = *(int*)((char*)s+0x90);
    *(int*)((char*)d+0x94) = *(int*)((char*)s+0x94);
    *(int*)((char*)d+0x98) = *(int*)((char*)s+0x98);
    *(int*)((char*)d+0x9c) = *(int*)((char*)s+0x9c);
    *(int*)((char*)d+0xa0) = *(int*)((char*)s+0xa0);
    *(int*)((char*)d+0xa4) = *(int*)((char*)s+0xa4);
    *(int*)((char*)d+0xa8) = *(int*)((char*)s+0xa8);
    *(int*)((char*)d+0xac) = *(int*)((char*)s+0xac);
    *(int*)((char*)d+0xb0) = *(int*)((char*)s+0xb0);
    *(int*)((char*)d+0xb4) = *(int*)((char*)s+0xb4);
    *(int*)((char*)d+0xb8) = *(int*)((char*)s+0xb8);
    *(int*)((char*)d+0xbc) = *(int*)((char*)s+0xbc);
    *(int*)((char*)d+0xc0) = *(int*)((char*)s+0xc0);
    *(int*)((char*)d+0xc4) = *(int*)((char*)s+0xc4);
    *(int*)((char*)d+0xc8) = *(int*)((char*)s+0xc8);
    *(int*)((char*)d+0xcc) = *(int*)((char*)s+0xcc);
    *(int*)((char*)d+0xd0) = *(int*)((char*)s+0xd0);
    *(int*)((char*)d+0xd4) = *(int*)((char*)s+0xd4);
    *(int*)((char*)d+0xd8) = *(int*)((char*)s+0xd8);
    return d;
}
