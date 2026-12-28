// flags: /O2 /GS- /TP /d2SSAOptimizer-
extern "C" {
int c1(); int sub_14061ef50(int* p){ if(p[10]>=0xc8 && !c1()) return 1; return 0; }
}
