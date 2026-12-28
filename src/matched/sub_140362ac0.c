typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
void sub_140362ac0(char* p, float x, float y, float* out) { out[1]=(x-*(float*)(p+0x10))/(*(float*)(p+0x18)-*(float*)(p+0x10))*(float)*(int*)(p+0x34); out[0]=(y-*(float*)(p+0x14))/(*(float*)(p+0x1c)-*(float*)(p+0x14))*(float)*(int*)(p+0x30); }
