// flags: /O2 /GS- /TP
extern "C" {
void* c1(void*,void*,int*); void c2(void*,void*); int sub_1407011b0(void* a,void* b,void* c){ int o; c2(c,c1(a,b,&o)); return o; }
}
