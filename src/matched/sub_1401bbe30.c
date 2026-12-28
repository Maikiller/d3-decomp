void sub_1401bbe50(void *);
void cleanup(void *);

extern "C" void sub_1401bbe30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1401bbe50(p);
}
