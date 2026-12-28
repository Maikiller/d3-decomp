extern bool sub_1401161e0(__int64, int);
bool f(__int64 *a) {
    if (a[4] && sub_1401161e0(a[4], (a[2] - 1) % *(int *)(a+3))) return true;
    return false;
}
