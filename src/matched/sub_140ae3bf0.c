void sub_1401ff7f0(void *);
void cleanup(void *);

extern "C" void sub_140ae3bf0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401ff7f0(p);
}
