typedef unsigned __int64 u64;
extern "C" void sub_140267150(void*,u64);
extern "C" bool sub_140455b90(char *h){ if((float)*(u64*)(h+0x10)/(float)*(u64*)h > *(float*)(h+0x18)){ sub_140267150(h,*(u64*)h*2); return true; } return false; }
