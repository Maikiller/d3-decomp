typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct N N; struct N { u16 a; u16 x; u32 d; u8 f8,f9; u8 y[6]; u64 p; u64 w; N* next; }; typedef struct { u64 p; u32 f9,d,v,a; u64 z; } V;
void sub_140393990(char* p, V* out, int* count, u16 val, int idx) { N* n=*(*(N***)(*(char**)(p+0x210)+(s64)idx*16+8)); while(n){ N* c=n; n=c->next; if(c->f8!=0xff){ V* o=&out[(*count)++]; o->p=c->p; o->f9=c->f9; o->d=c->d; o->v=val; o->a=c->a; o->z=0; } } }
