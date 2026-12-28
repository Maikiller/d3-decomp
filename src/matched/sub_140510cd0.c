char *a(void*); void b(void*);
void sub_140510cd0(char *p) {
    void **o = (void**)a(p + 0x238);
    if (*(int*)((char*)o + 0x1cb4)) { b(p); (*(void(**)(void*))((char*)*o + 0x110))(o); }
}
