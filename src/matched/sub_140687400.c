static __forceinline bool A(int x){switch(x){case 0x4de23: case 0x4de24: case 0x4de18: case 0: case 0x493e6: case 0x493ed: return true;} return false;}
bool f(int x){return !A(x) && x!=3;}
