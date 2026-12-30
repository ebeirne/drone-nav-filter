"""Replays the delay runs with the widest gap between filters and prints a timeline."""
import csv, subprocess, statistics as st
Q="V1_03_difficult"; SEED="20261110"
rows=list(csv.DictReader(open(f"results/heldout_{Q}.csv")))
d={}
for r in rows:
    if r["scenario"]=="delay": d.setdefault(r["run"],{})[r["variant"]]=r
gap=sorted(d.values(),key=lambda x:float(x["naive"]["max"])-float(x["protected"]["max"]))
print("delay runs",len(d),"protected worse",sum(float(x["protected"]["max"])>float(x["naive"]["max"]) for x in d.values()))
print("median max naive",round(st.median(float(x["naive"]["max"]) for x in d.values()),3),"protected",round(st.median(float(x["protected"]["max"]) for x in d.values()),3))
print("mean rejected protected",round(st.mean(float(x["protected"]["rejected"]) for x in d.values()),1),"false_rej",round(st.mean(float(x["protected"]["false_rej"]) for x in d.values()),1))
for x in gap[:2]:
    run=x["naive"]["run"]; t0=float(x["naive"]["t0"]); dur=float(x["naive"]["dur"])
    print(f"\n=== run {run} t0={t0:.2f} dur={dur:.2f} max naive {float(x['naive']['max']):.2f} protected {float(x['protected']['max']):.2f}")
    tr={}
    for v in (0,1):
        o=subprocess.run(["./nav_sim.exe","--seq",f"data/euroc/{Q}","--seed",SEED,"--replay",run,"--variant",str(v),"--trace",f"results/trace/r{run}_{v}.csv"],capture_output=True,text=True).stdout
        print(o.strip()); tr[v]=list(csv.DictReader(open(f"results/trace/r{run}_{v}.csv")))
    print(f"{'t-t0':>6} | {'nErr':>6}{'nNIS':>8}{'nVerr':>7} | {'pErr':>6}{'pNIS':>8}{'pVerr':>7}{'rej':>5}{'stat':>5}")
    for off in [-1,-.5,0,.1,.2,.3,.5,.75,1,1.5,2,3,4,6,8,dur-.5,dur,dur+.25,dur+.5,dur+1,dur+2,dur+4]:
        tt=t0+off
        n=min(tr[0],key=lambda r:abs(float(r["t"])-tt)); p=min(tr[1],key=lambda r:abs(float(r["t"])-tt))
        print(f"{off:6.2f} | {float(n['err']):6.2f}{float(n['nis']):8.1f}{float(n['verr']):7.2f} | {float(p['err']):6.2f}{float(p['nis']):8.1f}{float(p['verr']):7.2f}{p['rej']:>5}{p['status']:>5}")
