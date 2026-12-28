int f(unsigned int* p){
  switch (p[1]) { case 5: case 6: case 7: case 8:
    if (!(p[3] & 0x10000)) return 1; }
  return 0;
}
