typedef unsigned __int64 u64;
extern "C" void sub_1401c55c0(void*,u64);
extern "C" bool sub_1401c52c0(char *h){ if((float)*(u64*)(h+0x10)/(float)*(u64*)h > *(float*)(h+0x18)){ sub_1401c55c0(h,*(u64*)h*2); return true; } return false; }
