typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
typedef struct { int f0; int f1; int f2; int f3; int f4; int f5; int f6; int f7; int f8; int f9; int f10; int f11; int f12; int f13; int f14; int f15; int f16; int f17; int f18; int f19; int f20; int f21; int f22; int f23; int f24; int f25; int f26; int f27; int f28; int f29; } S;
S *sub_1401d0a00(S *d, S *s)
{
 d->f0=s->f0;
 d->f1=s->f1;
 d->f2=s->f2;
 d->f3=s->f3;
 d->f4=s->f4;
 d->f5=s->f5;
 d->f6=s->f6;
 d->f7=s->f7;
 d->f8=s->f8;
 d->f9=s->f9;
 d->f10=s->f10;
 d->f11=s->f11;
 d->f12=s->f12;
 d->f13=s->f13;
 d->f14=s->f14;
 d->f15=s->f15;
 d->f16=s->f16;
 d->f17=s->f17;
 d->f18=s->f18;
 d->f19=s->f19;
 d->f20=s->f20;
 d->f21=s->f21;
 d->f22=s->f22;
 d->f23=s->f23;
 d->f24=s->f24;
 d->f25=s->f25;
 d->f26=s->f26;
 d->f27=s->f27;
 d->f28=s->f28;
 d->f29=s->f29;
 return d;
}
