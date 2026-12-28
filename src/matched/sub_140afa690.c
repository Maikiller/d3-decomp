typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct O { char pad[0x28]; int k; } O;
void sub_140afa690(O **a, i64 top, i64 hole, O **val)
{
    while (hole > top) {
        i64 idx = (hole - 1) >> 1;
        if (!(a[idx]->k < (*val)->k)) break;
        a[hole] = a[idx];
        hole = idx;
    }
    a[hole] = *val;
}
