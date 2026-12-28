typedef unsigned __int64 u64;
u64 strlen(const char*);
#pragma intrinsic(strlen)
extern void F(char*,const char*,u64);
void f(char* d,u64 size,const char* s,u64 count){
  unsigned len=(unsigned)strlen(d);
  if((u64)len+1<size){
    int r=(int)size-len-1;
    r=(int)count<r?(int)count:r;
    r++;
    F(d+len,s,r);
  }
}
