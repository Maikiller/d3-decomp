/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
typedef void (*F)(void*,void*); __declspec(dllimport) void fr(void*);
void sub_140c43690(void *s, F **p){ if(p){ (*p)[4](s,p); fr(p); } }
