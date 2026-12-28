/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
#include <string.h>
extern void a(void*); struct V { W t; W pad[3]; I v; };
void *sub_140eadb70(V *p){ p->t=2; memset(&p->v,0,8); a(p); return p; }
