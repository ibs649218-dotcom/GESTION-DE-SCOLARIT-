import matplotlib.pyplot as plt
import numpy as np

n = np.arange(1, 101)

T = n

plt.plot(n, T, label="O(n)")
plt.xlabel("Nombre d'étudiants (n)")
plt.ylabel("Temps d'exécution relatif")
plt.title("Complexité de la recherche séquentielle")
plt.grid(True)
plt.legend()

plt.show()