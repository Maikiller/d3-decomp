typedef unsigned __int64 u64;
extern "C" void sub_140267320(void*,u64);
extern "C" bool sub_140540510(char *h){ if((float)*(u64*)(h+0x10)/(float)*(u64*)h > *(float*)(h+0x18)){ sub_140267320(h,*(u64*)h*2); return true; } return false; }
