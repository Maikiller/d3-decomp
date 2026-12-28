// flags: /O2 /GS- /TP
extern "C" {
int c1(void*,char*,void*,void*,int); int sub_140db0930(void* a,char* b,void* c,void* d){ int r=c1(a,b,c,d,4); if(!r) b[0x82]=6; return r; }
}
