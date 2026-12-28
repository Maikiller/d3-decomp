/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void a(void*); extern void b(int, void*, void*);
void sub_140b74ee0(char *p){ a(p); b(*(int*)(p+0x28), *(void**)(p+0x30), p+0x38); }
