void sub_140810310(void *);
void cleanup(void *);

extern "C" void sub_140325740(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140810310(p);
}
