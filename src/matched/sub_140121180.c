void sub_14011a380(void *);
void cleanup(void *);

extern "C" void sub_140121180(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14011a380(p);
}
