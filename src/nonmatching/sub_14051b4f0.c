struct E { E(); ~E(); char p[0x230]; };
struct O { char p[0x18]; int n; E* a; void init(); };
void O::init(){
  a = new E[0x40];
  n = 0;
}
