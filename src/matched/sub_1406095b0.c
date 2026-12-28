// flags: /O2 /GS- /TP
extern "C" {
void c1(int*); void sub_1406095b0(int* p){ int v[3]; v[0]=p[0]; v[1]=p[1]; v[2]=p[2]; c1(v); }
}
