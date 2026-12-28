import sys,re
sz=int(sys.argv[1]); hx=''
data=sys.stdin.buffer.read().decode('latin1','replace')
for ln in data.splitlines():
    m=re.match(r'\s+[0-9A-Fa-f]{8}:\s(.{0,48})',ln)
    if m: hx+=''.join(re.findall(r'\b[0-9A-Fa-f]{2}\b',m.group(1)))
sys.stdout.write(hx.lower())  # whole .text; _cmp trims padding and requires the same length
