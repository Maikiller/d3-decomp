void F(void*, const void*, unsigned __int64);
bool f(char* o, const void* d, int n){
  if (n > 0){ F(o+0x10, d, n); *(int*)(o+0x30) += n; }
  return true;
}
