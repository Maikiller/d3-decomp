/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void a(void*); extern void b(void*); extern void d(int);
void sub_140778370(char *p){ a(p); b(p); d(*(int*)(p+8)); }
