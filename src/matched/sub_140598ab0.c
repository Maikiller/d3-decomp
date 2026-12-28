#include <string.h>
int f(void*,void*,int bits){ int r=0; switch(bits){case 8: r=1; break; case 16: r=2; break; case 24: r=3; break;} return r; }