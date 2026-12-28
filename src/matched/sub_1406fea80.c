struct A { char p[0x50]; int x; };
void sub_14025e5c0(int *);
void sub_1406dda00(int *, int);
void sub_1406fe700(A *, int, int, int, int, int);
void sub_1406fea80(A *a, int b)
{
    int k[2];
    k[0] = a->x; k[1] = b;
    sub_14025e5c0(k);
    sub_1406dda00(k, 1);
    sub_1406fe700(a, b, 0, 0, 0, 0);
}
