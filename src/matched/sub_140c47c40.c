// flags: /O2 /GS- /TP
extern "C" {
void c1(const char*,char*); void sub_140c47c40(const char* f,...){ char* a=(char*)(&f+1); c1(f,a); }
}
