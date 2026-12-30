void sub_140566740(int), sub_140566780(int);
void sub_140566700(int n) {
    int q = n / 5;
    sub_140566740(q);
    sub_140566780(n - q * 5);
}
