typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct L{L *next,*prev;};struct O{__forceinline O(){} ~O();};struct S:O{__forceinline S(){char *t=(char*)this;L *n=(L*)(t+8);n->prev->next=n->next;n->next->prev=n->prev;n->prev=n;n->next=n;}};inline void *operator new(size_t,void*p){return p;}
#pragma code_seg()
void sub_140bbb4f0(void *t){new(t)S;}
