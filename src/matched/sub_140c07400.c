// flags: /O2 /GS- /TP
extern "C" {
void* c1(); void* c2(void*); void sub_140c07400(void** p){ void* r=c2(c1()); p[0]=r; p[1]=0; }
}
