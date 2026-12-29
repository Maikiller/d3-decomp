extern unsigned char sub_140a43990(int);
void sub_140a43a00(int *p) {
    int v = p[1];
    *p = v == -1 ? sub_140a43990(1) : v;
}
