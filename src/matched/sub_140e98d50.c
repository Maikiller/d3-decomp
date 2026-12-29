extern "C" void sub_140e998b0(void *);
extern "C" void *sub_140e98d50(char *p){ *(int*)(p+8)=0x55; *(int*)(p+0xc)=3; *(unsigned short*)(p+0x10)=0; sub_140e998b0(p); return p; }
