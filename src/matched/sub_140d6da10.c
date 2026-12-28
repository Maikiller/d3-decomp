/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
__declspec(noinline) static void a(char *p);
extern void b(void*);
void sub_140d6da10(char *p){ *(int*)(p+0x60)=0; *(int*)(p+0x98)=0; a(p); b(p); }
int gi,gj,gk; char gc[64];
#pragma code_seg(".text$zz")
__declspec(noinline) static void a(char *p){ int i=gi,j=gj,k=gk; while(i--){ p[j++]=(char)k++; } }
