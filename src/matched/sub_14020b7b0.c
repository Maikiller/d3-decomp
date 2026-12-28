typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *p);
struct __declspec(code_seg(".text$zz")) Arr { void *p; i64 n; i64 cap; __forceinline ~Arr() { if (cap >= 0) sub_140175be0(p); } };
struct __declspec(code_seg(".text$zz")) Val { Arr a; i64 x[2]; Arr b; };
struct __declspec(code_seg(".text$zz")) Node { Node *next; Val v; __forceinline void operator delete(void *p) { sub_140175be0(p); } };
struct Table {
    u64 count; Node **arr;
    void Clear();
};
void Table::Clear()
{
    if (arr) {
        for (u64 i = 0; i < count; i++) {
            for (Node *n = arr[i], *nx; n; n = nx) {
                nx = n->next;
                delete n;
            }
        }
        sub_140175be0(arr);
        arr = 0;
    }
}
