typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct O { char pad[0x28]; int k; } O;
O **sub_140afa580(O **a, O **b, O **c){ int x = (*a)->k, y = (*b)->k, z = (*c)->k; if (x < y) { if (y < z) return b; else if (x < z) return c; else return a; } else if (x < z) return a; else if (y < z) return c; else return b; }
