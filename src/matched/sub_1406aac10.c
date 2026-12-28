struct It { char* p; };
extern "C" bool sub_1401f0760(It*, It*); extern "C" void sub_14089bfc0(char*, char*);
extern "C" char* sub_1406aac10(It first, It last, char* dest) {
    for (char* p = first.p; sub_1401f0760(&first, &last); first.p = p) { sub_14089bfc0(dest, p); p += 0x28; dest += 0x28; }
    return dest;
}
