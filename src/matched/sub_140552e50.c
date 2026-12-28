void sub_140552ee0(void *);
void cleanup(void *);

extern "C" void sub_140552e50(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140552ee0(p);
}
