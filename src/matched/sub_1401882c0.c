typedef void (*F)(void*,void*,void*,void*);
int f(void**o,char*s,void*c,void*d){ ((F)(((void**)*o)[4]))(o,*(void**)(s+0x20),d,c); return 1; }
