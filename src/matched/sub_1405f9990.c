// flags: /O2 /GS- /TP
extern "C" {
void c1(unsigned char,void*,void*,int,int,void*); void sub_1405f9990(unsigned char* p,int a,void* b){ c1(p[0],p+8,*(void**)(p+0x10),*(int*)(p+0x18),a,b); }
}
