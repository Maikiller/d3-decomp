extern "C" void* memset(void*,int,unsigned __int64);
extern "C" void sub_1407909f0(void*); extern "C" void sub_140523580(void*); extern "C" void sub_140af70a0(void*);
struct U { void* ptr; void clear(){ if (ptr) sub_140af70a0(this); } };
void sub_140791430(char* p){
  if ((*(p+0x10) & 1) && *(void**)(p+0x18)) sub_1407909f0(*(void**)(p+0x18));
  sub_140523580(p+0x20);
  memset(p+0x10, 0, 4);
  ((U*)(p+8))->clear();
}
