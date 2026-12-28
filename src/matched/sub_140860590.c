typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
typedef struct{int k;u64 v;}E; typedef struct{int a[0x200];int n800;int b[0x200];int n1004;E e[32];int n;}S;
void sub_140860590(S *s)
{
 i64 i;
 s->n800=0; s->n=0; s->n1004=0;
 for(i=0;i<0x200;i++){ s->a[i]=-1; s->b[i]=-1; }
 s->e[0].k=-1; s->e[0].v=0;
 s->e[1].k=-1; s->e[1].v=0;
 s->e[2].k=-1; s->e[2].v=0;
 s->e[3].k=-1; s->e[3].v=0;
 s->e[4].k=-1; s->e[4].v=0;
 s->e[5].k=-1; s->e[5].v=0;
 s->e[6].k=-1; s->e[6].v=0;
 s->e[7].k=-1; s->e[7].v=0;
 s->e[8].k=-1; s->e[8].v=0;
 s->e[9].k=-1; s->e[9].v=0;
 s->e[10].k=-1; s->e[10].v=0;
 s->e[11].k=-1; s->e[11].v=0;
 s->e[12].k=-1; s->e[12].v=0;
 s->e[13].k=-1; s->e[13].v=0;
 s->e[14].k=-1; s->e[14].v=0;
 s->e[15].k=-1; s->e[15].v=0;
 s->e[16].k=-1; s->e[16].v=0;
 s->e[17].k=-1; s->e[17].v=0;
 s->e[18].k=-1; s->e[18].v=0;
 s->e[19].k=-1; s->e[19].v=0;
 s->e[20].k=-1; s->e[20].v=0;
 s->e[21].k=-1; s->e[21].v=0;
 s->e[22].k=-1; s->e[22].v=0;
 s->e[23].k=-1; s->e[23].v=0;
 s->e[24].k=-1; s->e[24].v=0;
 s->e[25].k=-1; s->e[25].v=0;
 s->e[26].k=-1; s->e[26].v=0;
 s->e[27].k=-1; s->e[27].v=0;
 s->e[28].k=-1; s->e[28].v=0;
 s->e[29].k=-1; s->e[29].v=0;
 s->e[30].k=-1; s->e[30].v=0;
 s->e[31].k=-1; s->e[31].v=0;

}
