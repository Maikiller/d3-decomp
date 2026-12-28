typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct N N; struct N { u16 a; u16 p; u8 b; u8 q[3]; u8 f8, f9; u8 r[0x16]; N* next; }; typedef struct { u16 v,a; u8 b,z,c,d; } V;
void sub_140389c20(char* p, V* out, int* count, u16 val, int idx) { N* n=*(*(N***)(*(char**)(p+0x1200)+(s64)idx*16+8)); while(n){ N* c=n; n=c->next; if(c->f8!=0xff){ V* o=&out[(*count)++]; o->v=val; o->a=c->a; o->b=c->b; o->z=0; o->c=c->f8; o->d=c->f9; } } }
