#!/usr/bin/env python3
import json, math
d = json.load(open("results.json"))
cp = {int(k): v for k, v in d["checkpoints"].items()}
july = {100:762,300:2682,1000:11056,3000:38160,10000:145188,30000:486308,100000:1806176,200000:3825024}
for k, v in july.items():
    assert cp[k] == v, (k, cp[k], v)
xs = sorted(cp)
assert all(cp[xs[i]] < cp[xs[i+1]] for i in range(len(xs)-1))
assert d["T_X"] == cp[d["X"]] == 45289846
r = d["T_X"] / (d["X"] * math.log(d["X"]))
assert abs(r - d["ratio_T_over_X_log_X_at_2000000"]) < 1e-12
ratios = [cp[x]/(x*math.log(x)) for x in xs if x >= 10000]
assert all(ratios[i] > ratios[i+1] for i in range(len(ratios)-1)), ratios
assert d["Q_X"] == 0 and d["max_tau"] == 4096
print(f"checkpoints monotone, July values reproduced, ratio at 2e6 = {r:.12f}")
print("VERIFY PASS")
