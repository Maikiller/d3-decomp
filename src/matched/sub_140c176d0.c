typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
char* sub_140c176d0(char* s){ char* last=0; char* p; for(p=s;*p;p++){ if(*p=='/'||*p=='\\') last=p; } return last?last+1:s; }
