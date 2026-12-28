// flags: /O2 /GS- /TP
extern "C" {
void c1(void*); void sub_140e44bf0(void** p){ if(*p!=(void*)(p+1)){ c1(*p); *p=0; } }
}
