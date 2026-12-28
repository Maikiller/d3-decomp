#include <string.h>
#include <algorithm>
typedef unsigned long long u64; typedef unsigned u32; typedef long long i64; typedef unsigned char u8; typedef unsigned short u16;
struct E{int id; u16 next; char p[0x1a];}; struct S{char p[0x100]; u32 cap; char p1[4]; u16 head; u16 p2; int used; u16 q0; u16 tail; int freen; char p3[8]; E* arr;}; void f(S* s){ if(s){ s->freen=s->cap; s->used=0; s->head=0xffff; s->tail=0; for(u16 i=0;i<s->cap;++i){ E* e=&s->arr[i]; e->id=-1; e->next=i+1; } s->arr[s->cap-1].next=0xffff; } }