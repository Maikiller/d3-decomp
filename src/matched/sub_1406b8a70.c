struct It { char* p; };
extern "C" bool sub_1401f0760(It*, It*); extern "C" void sub_140950000(char*, char*);
extern "C" char* sub_1406b8a70(It first, It last, char* dest) {
    for (char* p = first.p; sub_1401f0760(&first, &last); first.p = p) { sub_140950000(dest, p); p += 0x30; dest += 0x30; }
    return dest;
}
