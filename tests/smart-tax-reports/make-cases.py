"""Synthetic ownership and closure branch matrix; no customer data."""
import json
from pathlib import Path

cases=[]
def equity(shares, types=None, gps=None, company=True):
    cases.append(dict(id=f'equity-{len(cases):03}',kind='equity',companyRules=company,
        owners=[dict(share=s,type=(types or [0]*len(shares))[i],gp=(gps or [False]*len(shares))[i]) for i,s in enumerate(shares)]))
for shares in [[100],[50,50],[51,49],[55,45],[67,33],[66.67,33.33],[34,33,33],[40,30,30],[90,10],
               [60,20,20],[25]*4,[20]*5,[10]*10,[33.33,33.33,33.34],[99.99,0.01]]:
    equity(shares)
for edge in [10,20,33,34,50,51,55,60,66.67,67,75,90]:
    for delta in [-0.01,0,0.01]: equity([round(edge+delta,2),round(100-edge-delta,2)])
for kind in range(4):
    equity([60,40],[kind,0]); equity([60,40],[kind,1])
    equity([1,99],[kind,0],[True,False],False)
equity([40,30,30],[0,1,3],[True,True,False],False)
equity([60,40],[0,1],[True,True],False)

def closure(b,t=0,e=0,r=0):
    cases.append(dict(id=f'closure-{len(cases):03}',kind='closure',balances=b,taxpayer=t,enterprise=e,region=r))
positive=[120000,30000,40000,50000,20000,10000,20000,30000,12000,8000,9000,21000,100000,10000,15000,45000,270000,100000]
for t in range(2):
    for e in range(3):
        for r in range(3):
            closure(positive,t,e,r)
            negative=positive.copy()
            for i in [1,5,8,10,11,15]: negative[i]=-negative[i]
            closure(negative,t,e,r)
for field in range(18):
    b=[0]*18; b[16]=100000; b[17]=20000
    for amount in [0,0.01,9.99,10,10.01,99.99,100,100.01,10000000]:
        value=b.copy(); value[field]=amount; closure(value)
    if field in [1,5,8,10,11,15]:
        value=b.copy(); value[field]=-30000; closure(value,1,2,2)
path=Path(__file__).with_name('cases.json')
path.write_text(json.dumps(cases,ensure_ascii=False,separators=(',',':')),encoding='utf8')
print(len(cases),'synthetic cases')
