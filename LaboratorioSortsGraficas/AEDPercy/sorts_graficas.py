import matplotlib.pyplot as plt
import pandas as pd
from google.colab import files

try:
    # Pandas: para leer el archivo y estructurar automáticamente en columnas
    df = pd.read_csv("resultados_sort.csv")
    print("[!] Archivo 'resultados_sort.csv' cargado correctamente.")
except FileNotFoundError:
    print("[-] Error: No se encontró el archivo 'resultados_sort.csv'.")
    print("    Asegúrate de correr primero tu programa en C++ para generarlo.")
    exit()

# 1 fila, 2 columnas de gráficos
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))

# GRÁFICA 1: ESCALA LINEAL (Muestra el crecimiento destructivo de O(N²))
# df.columns[1:] toma nom de algoritmos, ignora columna 'Tamano'
for algoritmo in df.columns[1:]:
    ax1.plot(df["Tamano"], df[algoritmo], marker="o", linewidth=2, label=algoritmo)

ax1.set_title("Escala Lineal: Crecimiento Real $O(N^2)$", fontsize=12, fontweight="bold")
ax1.set_xlabel("Tamaño del Vector ($N$)", fontsize=10)
ax1.set_ylabel("Tiempo de Ejecución (ms)", fontsize=10)
ax1.grid(True, linestyle="--", alpha=0.6)
ax1.legend()

# GRÁFICA 2: ESCALA LOGARÍTMICA (Zoom para ver la pelea de los rápidos O(N log N))
for algoritmo in df.columns[1:]:
    ax2.plot(df["Tamano"], df[algoritmo], marker="o", linewidth=2, label=algoritmo)

# transformar los ejes a potencias de 10 (Log)
ax2.set_xscale("log")
ax2.set_yscale("log")

ax2.set_title("Escala Logarítmica: Detalle de Algoritmos Eficientes", fontsize=12, fontweight="bold")
ax2.set_xlabel("Tamaño del Vector ($Log\ N$)", fontsize=10)
ax2.set_ylabel("Tiempo de Ejecución ($Log\ ms$)", fontsize=10)
# 'which="both"' para líneas de la cuadrícula principales y secundarias
ax2.grid(True, which="both", linestyle="--", alpha=0.5)
ax2.legend()

# 3. Ajustar el diseño, mostrar en pantalla
plt.tight_layout()
print("[!] Abriendo ventana gráfica. Cérrala cuando termines de analizar.")

# Para exportar imagen
nombre_imagen = "grafica_rendimiento_sorts.png"
plt.savefig(nombre_imagen, dpi=300, bbox_inches='tight')
print(f"[!] Imagen guardada en Colab como: {nombre_imagen}")

# Descarga automática de la imagen a tu computadora
files.download(nombre_imagen)

# Mostrar en el cuaderno de Colab
plt.show()
