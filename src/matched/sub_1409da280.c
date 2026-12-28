typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; typedef struct { void (*f0)(O*, int); } V; struct O { V *vt; };
void sub_1409da280(u8 *p) {
  if (*(int*)(p+0x58) == 0x6e) { O *x = *(O**)(p+0x50); if (x) x->vt->f0(x, 1); }
  *(int*)(p+0x58) = 0;
}
