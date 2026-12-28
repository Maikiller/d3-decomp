void sub_140ae3b50(void *);
void cleanup(void *);

extern "C" void sub_140ae3c50(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140ae3b50(p);
}
