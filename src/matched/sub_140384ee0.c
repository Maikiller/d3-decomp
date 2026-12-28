typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { u64 p; u64 q,r; int a,b,c,d,e,f,g; } D;
int sub_140384ee0(int* s, D* d) { d->p=0; d->a=s[0]; d->b=s[1]; d->c=s[0]; d->d=s[1]; d->e=s[2]; switch(s[3]){ case 0x15: case 0x16: d->f=0x20; d->g=1; return 1; } d->f=0; return 0; }
