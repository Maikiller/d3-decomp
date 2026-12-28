// flags: /O2 /GS- /TP
extern "C" {
struct H{long long v;}; struct B{float x,y;}; void c1(H*,B*); float sub_1403c1a50(){ B b; H h={1}; c1(&h,&b); return b.x; }
}
