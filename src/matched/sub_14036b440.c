// sub_14036b440 (31 bytes) flags: /O2 /GS- /TP
struct R { char p[0x18]; unsigned char b; };
extern char gx;
R* sub_1401983c0(void*);
int f(){ return (sub_1401983c0(&gx)->b >> 2) & 1; }
