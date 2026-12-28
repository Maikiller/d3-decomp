extern "C" void sub_14017b820(void*, void*, __int64);
char* sub_14057b8a0(char* f, char* l, char* d){ for (; f != l; d += 0x28, f += 0x28) sub_14017b820(d, *(void**)f, *(__int64*)(f+8)); return d; }
