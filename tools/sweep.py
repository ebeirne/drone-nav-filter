"""Sweeps monitor settings on development seeds only. The final campaign uses a new seed."""
import csv, subprocess, sys, statistics as st
print(f"{'window':>7}{'limit':>7}{'nomFalse%':>10}{'silent%':>9}{'driftSil%':>10}{'delaySil%':>10}{'offsetSil%':>11}")
for w in (1,2,3,5):
    for l in (0.4,0.6,0.8,1.0,1.5):
        subprocess.run(['./nav_sim.exe','--runs','900','--seed','3','--out','results/sweep.csv','--shadow_window',str(w),'--shadow_limit',str(l)],check=True,stderr=subprocess.DEVNULL)
        rows=[r for r in csv.DictReader(open('results/sweep.csv')) if r['variant']=='protected']
        by=lambda s:[r for r in rows if r['scenario']==s]
        sil=lambda v:100*sum(float(r['silent_s'])>0.5 for r in v)/len(v)
        nom=by('nominal')
        print(f"{w:7}{l:7}{100*sum(float(r['flagged_s'])>0 for r in nom)/len(nom):10.1f}{sil(rows):9.1f}{sil(by('drift')):10.1f}{sil(by('delay')):10.1f}{sil(by('offset')):11.1f}",flush=True)
