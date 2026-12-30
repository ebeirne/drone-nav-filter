"""Retune on V1_01_easy only. V1_02 and V1_03 stay held out for the final score."""
import csv, subprocess
print(f"{'biasWin':>8}{'biasLim':>8}{'shadow':>8}{'nomFalse%':>10}{'flagged_s':>10}{'driftSil%':>10}{'allSil%':>8}")
for w,l,s in [(20,25,1.0),(20,25,1e9),(20,40,1e9),(20,60,1e9),(20,100,1e9),(20,160,1e9),(20,1e9,1.0),(20,1e9,2.0),(20,1e9,3.0),(20,1e9,1e9),(20,60,2.0),(20,100,2.0),(20,160,2.0),(40,60,2.0),(40,100,2.0)]:
    subprocess.run(["./nav_sim.exe","--seq","data/euroc/V1_01_easy","--runs","900","--seed","4","--threads","8","--out","results/sweep.csv","--bias_window",str(w),"--bias_limit",str(l),"--shadow_limit",str(s)],check=True,stderr=subprocess.DEVNULL)
    rows=[r for r in csv.DictReader(open("results/sweep.csv")) if r["variant"]=="protected"]
    by=lambda n:[r for r in rows if r["scenario"]==n]
    sil=lambda v:100*sum(float(r["silent_s"])>.5 for r in v)/len(v)
    nom=by("nominal")
    print(f"{w:8}{l:8g}{s:8g}{100*sum(float(r['flagged_s'])>0 for r in nom)/len(nom):10.1f}{sum(float(r['flagged_s']) for r in nom)/len(nom):10.1f}{sil(by('drift')):10.1f}{sil(rows):8.1f}",flush=True)
