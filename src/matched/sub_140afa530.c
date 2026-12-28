typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct O { char pad[0x28]; int k; } O;
void sub_140afa530(O **first, O **last)
{
    O **i;
    for (i = first + 1; i != last; ++i) {
        O *v = *i, **j = i;
        while (j != first && v->k < (*(j - 1))->k) { *j = *(j - 1); --j; }
        *j = v;
    }
}
