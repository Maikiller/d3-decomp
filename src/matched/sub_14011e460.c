char g1(void*); char g2(void*); char f(void*p){if(g1(p)) return g2(p); return 0;}
