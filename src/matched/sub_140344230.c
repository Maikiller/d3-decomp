typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { int k; char pad[0x14]; } E18;
E18* sub_140344230(E18* first, E18* last) { E18* next; if(first==last) return last; next=first+1; while(next!=last){ if(first->k==next->k) return first; ++first; ++next; } return last; }
