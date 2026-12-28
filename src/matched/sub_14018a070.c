void sub_14018a0d0(void *, int, size_t);
void sub_14018a070(size_t *self)
{
    size_t pos = self[3];
    sub_14018a0d0(self, 0, ((pos + 7) & ~(size_t)7) - pos);
}
