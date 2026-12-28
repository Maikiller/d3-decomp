void sub_14097cf70(void *);
void cleanup(void *);

extern "C" void sub_14060b340(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14097cf70(p);
}
