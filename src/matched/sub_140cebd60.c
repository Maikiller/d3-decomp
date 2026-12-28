typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{u8 p[0x3c]; u8 fl; u8 q[3]; int pos;}T;
typedef struct{u8*a; T*t; u8 p[0xe4]; u8 sf4; u8 q[0xb]; int lim; u8 s104; u8 done;}S;
int sub_140cebd60(S*s){ T*t=s->t; u8*a=s->a; if(!s->done){ int c=t->pos; if(c<s->lim){ u8 v=(a[0xc06]&0x20)?s->s104:s->sf4; c+=v*4; t->pos=c; if(c>=s->lim){ t->pos=s->lim; s->done=1; } } else if(c>s->lim){ if(a[0xc06]&0x20) c-=s->s104<<2; else c-=s->sf4<<2; t->pos=c; if(c<s->lim){ t->pos=s->lim; s->done=1; } } t->fl|=1; } return 0; }
