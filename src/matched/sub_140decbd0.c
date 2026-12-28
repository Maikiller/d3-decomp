void sub_140dec870(void *);
void cleanup(void *);

extern "C" void sub_140decbd0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140dec870(p);
}
