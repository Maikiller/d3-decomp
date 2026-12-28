struct C { void* a; void* b; };
extern "C" void* sub_1401f7cd0(void*, C*); extern "C" void* sub_14010e1b0(void*, C*); extern "C" void* sub_1402c08d0(void*, C*);
extern "C" void sub_1405bd550(void*, void*, void*, void*, void*, void*);
void sub_1405bd5d0(char* t, void* x, void* y){
  C c; c.b = x; c.a = y;
  sub_1405bd550(*(void**)t, sub_14010e1b0(t+0x30,&c), sub_14010e1b0(t+0x20,&c), sub_1402c08d0(t+0x18,&c), sub_14010e1b0(t+0xc,&c), sub_1401f7cd0(t+8,&c));
}
