from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

csv_path = Path.cwd().parent / "Saidas" / "resultados.csv"
out_dir = Path.cwd().parent / "Graficos"
out_dir.mkdir(parents=True, exist_ok=True)

df = pd.read_csv(csv_path, sep=";")

for col in [
    "n",
    "comparacoes_construcao",
    "comparacoes_consulta",
    "tempo_construcao_ms",
    "tempo_consulta_ms",
]:
    df[col] = pd.to_numeric(df[col], errors="coerce")

rec = df[df["metodo"].str.strip() == "recursiva"].sort_values("n")
it = df[df["metodo"].str.strip() == "iterativa"].sort_values("n")

plt.rcParams.update({
    "font.family": "serif",
    "axes.grid": True,
    "grid.alpha": 0.3,
    "figure.dpi": 150,
})


def salvar(nome: str) -> None:
    caminho = out_dir / nome
    plt.tight_layout()
    plt.savefig(caminho, bbox_inches="tight")
    plt.close()
    print("gerado:", caminho)


# 1) Comparacoes na construcao
plt.figure(figsize=(7.2, 4.2))
plt.plot(rec["n"], rec["comparacoes_construcao"], "o-", label="Recursiva", markersize=3)
plt.plot(it["n"], it["comparacoes_construcao"], "s--", label="Iterativa", markersize=3)
plt.xlabel("Tamanho da entrada ($n$)")
plt.ylabel("Comparacoes na construcao")
plt.title("Figura 1 - Comparações na construcao da ABB")
plt.legend()
plt.ticklabel_format(style="sci", axis="y", scilimits=(0, 0))
salvar("comparacoes_construcao.png")

# 2) Comparacoes na consulta
plt.figure(figsize=(7.2, 4.2))
plt.plot(rec["n"], rec["comparacoes_consulta"], "o-", label="Recursiva", markersize=3)
plt.plot(it["n"], it["comparacoes_consulta"], "s--", label="Iterativa", markersize=3)
plt.xlabel("Tamanho da entrada ($n$)")
plt.ylabel("Comparacoes na consulta")
plt.title("Figura 2 - Comparações na consulta da ABB")
plt.legend()
plt.ticklabel_format(style="sci", axis="y", scilimits=(0, 0))
salvar("comparacoes_consulta.png")

# 3) Tempo de construcao (media das 5 execucoes validas)
plt.figure(figsize=(7.2, 4.2))
plt.plot(rec["n"], rec["tempo_construcao_ms"], "o-", label="Recursiva", markersize=3)
plt.plot(it["n"], it["tempo_construcao_ms"], "s--", label="Iterativa", markersize=3)
plt.xlabel("Tamanho da entrada ($n$)")
plt.ylabel("Tempo medio de construcao (ms)")
plt.title("Figura 3 - Tempo medio de construção da ABB (5 rodadas)")
plt.legend()
salvar("tempo_construcao.png")

# 4) Tempo de consulta
plt.figure(figsize=(7.2, 4.2))
plt.plot(rec["n"], rec["tempo_consulta_ms"], "o-", label="Recursiva", markersize=3)
plt.plot(it["n"], it["tempo_consulta_ms"], "s--", label="Iterativa", markersize=3)
plt.xlabel("Tamanho da entrada ($n$)")
plt.ylabel("Tempo medio de consulta (ms)")
plt.title("Figura 4 - Tempo medio de consulta da ABB (5 rodadas)")
plt.legend()
salvar("tempo_consulta.png")

# 5) Comparacoes / (n log2 n) — fator empirico
n = rec["n"].to_numpy(dtype=float)
nlogn = n * np.log2(n)
fator_c = rec["comparacoes_construcao"].to_numpy(dtype=float) / nlogn
fator_q = rec["comparacoes_consulta"].to_numpy(dtype=float) / nlogn

plt.figure(figsize=(7.2, 4.2))
plt.plot(n, fator_c, "o-", label="Construcao / (n log2 n)", markersize=3)
plt.plot(n, fator_q, "s--", label="Consulta / (n log2 n)", markersize=3)
plt.xlabel("Tamanho da entrada ($n$)")
plt.ylabel("Fator empirico")
plt.title("Figura 5 - Comparações normalizadas por $n\\log_2 n$")
plt.legend()
salvar("fator_empirico.png")

print("OK")
