struct It { char* p; };
extern "C" bool sub_1401f0760(It*, It*); extern "C" void sub_140b3cbc0(char*, char*);
extern "C" char* sub_140b3bb70(It first, It last, char* dest) {
    for (char* p = first.p; sub_1401f0760(&first, &last); first.p = p) { sub_140b3cbc0(dest, p); p += 0x50; dest += 0x50; }
    return dest;
}
