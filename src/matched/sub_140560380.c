int f(void*a, int k){
  int t[5]={1,2,3,4,400};
  int n=0;
  for(int i=0;i<5;i++){ n++; if(k==t[i]) return n; }
  return -1;
}
