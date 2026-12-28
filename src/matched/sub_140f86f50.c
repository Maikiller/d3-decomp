// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x4, object via mov [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$3 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct I56{int a[14]; I56(); I56(int); I56(const I56&); ~I56(); int x(); void v(); const char* p();}; void gI56(const I56&); void gvI56(I56); I56 mkI56();
I56 sub_140f86f50(int a0,int a1,const L8& z){ { L8 v = cond() ? mkL8() : L8(); sink(&v); } I56 res; { L8 v = cond() ? mkL8() : L8(); sink(&v); } return res; }
