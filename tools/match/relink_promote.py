#!/usr/bin/env python3
# Promove no matched.csv as STRUCT provadas pelo relink (EXACT-RELINK) para exact,
# com fonte 'relink'. As DIFERE genuinas (codegen difere) sao marcadas p/ reauditoria.
# Uso: relink_promote.py <relink_result.csv> [--apply]
import sys, csv, os
REPO=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MC=REPO+'/docs/data/matched.csv'
res=sys.argv[1]; apply='--apply' in sys.argv
promote=set(); diverge=set()
for r in csv.DictReader(open(res)):
    va='0x'+r['va'].lower()
    if r['resultado']=='EXACT-RELINK': promote.add(va)
    elif r['resultado']=='DIFERE' and (r.get('nota') or '')=='codegen_difere': diverge.add(va)
rows=list(csv.reader(open(MC)))
hdr=rows[0]; out=[hdr]; np=0; nd=0
for row in rows[1:]:
    va=row[0].lower()
    if va in promote and len(row)>=6 and row[4]=='struct':
        binf=REPO+'/src/matched/%s.bin'%row[1]
        if os.path.exists(binf):
            row[3]='relink'; row[4]='exact'; np+=1
    elif va in diverge and len(row)>=6:
        if len(row)==6: row.append('falso-struct:relink codegen difere')
        else: row[6]='falso-struct:relink codegen difere'
        nd+=1
    out.append(row)
print('promover STRUCT->exact: %d | marcar falso-struct: %d' % (np,nd))
if apply:
    with open(MC,'w',newline='') as f: csv.writer(f).writerows(out)
    print('matched.csv atualizado')
else:
    print('(dry-run; use --apply)')
