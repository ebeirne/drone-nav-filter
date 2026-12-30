"""Diagnostic experiment on recovery modes. Compares results; it changes no defaults."""
import csv, subprocess
LIM={"dropout":1,"outlier":.5,"delay":1,"imu_bias":1,"imu_gap":1,"offset":99,"drift":99,"combined":99,"nominal":99}
print(f"{'flight':16}{'mode':>5}{'delay<=1':>9}{'gap<=1':>8}{'bias<=1':>8}{'drop<=1':>8}{'outl<=.5':>9}{'silent%':>8}{'nomFalse':>9}{'combWorst':>10}{'offWorst':>9}{'diverged':>9}{'flag_s':>7}")
for q in ("V1_01_easy","V1_02_medium","V1_03_difficult"):
    for mode,name in ((0,"cur"),(1,"pos"),(2,"off")):
        subprocess.run(["./nav_sim.exe","--seq",f"data/euroc/{q}","--runs","2700","--seed","7","--threads","12","--out","results/exp.csv","--reacquire_mode",str(mode)],check=True,stderr=subprocess.DEVNULL)
        r=[x for x in csv.DictReader(open("results/exp.csv")) if x["variant"]=="protected"]
        S=lambda n:[x for x in r if x["scenario"]==n]
        P=lambda n:100*sum(float(x["max"])<=LIM[n] for x in S(n))/len(S(n))
        W=lambda n:max(float(x["max"]) for x in S(n))
        print(f"{q:16}{name:>5}{P('delay'):9.1f}{P('imu_gap'):8.1f}{P('imu_bias'):8.1f}{P('dropout'):8.1f}{P('outlier'):9.1f}{100*sum(float(x['silent_s'])>.5 for x in r)/len(r):8.2f}{100*sum(float(x['flagged_s'])>0 for x in S('nominal'))/len(S('nominal')):9.1f}{W('combined'):10.2f}{W('offset'):9.2f}{sum(int(x['diverged']) for x in r):9}{sum(float(x['flagged_s']) for x in r)/len(r):7.1f}",flush=True)
    n=[x for x in csv.DictReader(open("results/exp.csv")) if x["variant"]=="naive"]
    S=lambda k:[x for x in n if x["scenario"]==k]
    P=lambda k,l:100*sum(float(x["max"])<=l for x in S(k))/len(S(k))
    print(f"{q:16}{'plain':>5}{P('delay',1):9.1f}{P('imu_gap',1):8.1f}{P('imu_bias',1):8.1f}{P('dropout',1):8.1f}{P('outlier',.5):9.1f}{100*sum(float(x['silent_s'])>.5 for x in n)/len(n):8.2f}{'':9}{max(float(x['max']) for x in S('combined')):10.2f}{max(float(x['max']) for x in S('offset')):9.2f}{sum(int(x['diverged']) for x in n):9}")
