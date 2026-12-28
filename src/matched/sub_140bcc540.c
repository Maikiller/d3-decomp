/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void a(void*);
void *sub_140bcc540(char *p){ *(I*)(p+0x58)=0; p[0x60]=2; a(p); return p; }
