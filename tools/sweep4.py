"""Tunes the mode 3 velocity limit on V1 flights only. V2 flights stay unseen."""
import csv, subprocess
LIM={"dropout":1,"outlier":.5,"delay":1,"imu_bias":1,"imu_gap":1}
print(f"{'limit':>6}{'flight':>6}{'delay':>7}{'gap':>7}{'bias':>7}{'drop':>7}{'outl':>7}{'silent':>8}{'nomF':>6}{'combW':>7}{'diverg':>7}",flush=True)
import sys
MODE=sys.argv[1] if len(sys.argv)>1 else "3"
VALS=[float(v) for v in sys.argv[2].split(",")] if len(sys.argv)>2 else [0.3,0.6,1.0,1.5,2.5,4.0]
for lim in VALS:
    for q in ("V1_01_easy","V1_02_medium","V1_03_difficult"):
        subprocess.run(["./nav_sim.exe","--seq",f"data/euroc/{q}","--runs","1800","--seed","8","--threads","14","--out","results/s4.csv","--reacquire_mode",MODE,"--vel_limit" if MODE=="3" else "--vel_sigma",str(lim)],check=True,stderr=subprocess.DEVNULL)
        r=[x for x in csv.DictReader(open("results/s4.csv")) if x["variant"]=="protected"]
        S=lambda n:[x for x in r if x["scenario"]==n]
        P=lambda n:100*sum(float(x["max"])<=LIM[n] for x in S(n))/len(S(n))
        print(f"{lim:6}{q[:5]:>6}{P('delay'):7.1f}{P('imu_gap'):7.1f}{P('imu_bias'):7.1f}{P('dropout'):7.1f}{P('outlier'):7.1f}{100*sum(float(x['silent_s'])>.5 for x in r)/len(r):8.2f}{100*sum(float(x['flagged_s'])>0 for x in S('nominal'))/len(S('nominal')):6.1f}{max(float(x['max']) for x in S('combined')):7.2f}{sum(int(x['diverged']) for x in r):7}",flush=True)
