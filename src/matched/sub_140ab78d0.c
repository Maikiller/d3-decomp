extern "C" void sub_14091dd60(void*, void*, __int64);
char* sub_140ab78d0(char* f, char* l, char* d){ for (; f != l; d += 0x38, f += 0x38) sub_14091dd60(d, *(void**)f, *(__int64*)(f+8)); return d; }
