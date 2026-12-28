/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
__declspec(dllimport) void fr(void*);
void sub_140c39350(char *p){ fr(*(void**)(p+0x18)); *(I*)(p+0x18)=0; }
