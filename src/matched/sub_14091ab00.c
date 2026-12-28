extern "C" void sub_14017b950(void*, void*, __int64);
char* sub_14091ab00(char* f, char* l, char* d){ for (; f != l; d += 0x28, f += 0x28) sub_14017b950(d, *(void**)f, *(__int64*)(f+8)); return d; }
