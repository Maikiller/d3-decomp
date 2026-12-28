typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_1409e8320(int key, int *tab) { int lo = 0, hi = 0x100; do { int mid = (lo + hi) >> 1; hi = key < tab[mid] ? mid : hi; lo = key < tab[mid] ? lo : mid; } while (hi - lo != 1); return lo; }
