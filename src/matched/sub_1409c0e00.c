extern "C" void* memset(void*,int,unsigned __int64);
extern "C" void sub_140790f60(void*); extern "C" void sub_14064c610(void*); extern "C" void sub_140af70a0(void*);
struct U { void* ptr; void clear(){ if (ptr) sub_140af70a0(this); } };
void sub_1409c0e00(char* p){
  if ((*(p+0x10) & 1) && *(void**)(p+0x18)) sub_140790f60(*(void**)(p+0x18));
  sub_14064c610(p+0x20);
  memset(p+0x10, 0, 4);
  ((U*)(p+8))->clear();
}
