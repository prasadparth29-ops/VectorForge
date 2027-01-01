import matplotlib.pyplot as plt
import pandas as pd

df=pd.read_csv("benchmark_results.csv")
print(df.head())
x=df["ivf_latency_ms"]
y=df["recall"]
plt.plot(x,y,marker='o')
plt.xlabel("IVF Query Latency (ms)")
plt.ylabel("Recall@10")
plt.title("Recall@10 vs Query Latency")
plt.savefig("recall_vs_latency.png")
plt.grid(True)
plt.show()