/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void a(void*);
void sub_140f0b390(char *p){ a(p); *(I*)(p+0x10)=0; *(I*)(p+0x18)=0; p[0x38]=0; }
