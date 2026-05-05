import time
import itertools

# --- SOLUCIÓN BASE: FUERZA BRUTA ---
# Complejidad: O(2^n * m)
def vertex_cover_brute_force(nodes, edges):
    n = len(nodes)
    # Probamos subconjuntos de tamaño creciente de 1 a n
    for k in range(1, n + 1):
        for subset in itertools.combinations(nodes, k):
            # Verificamos si el subconjunto cubre todas las aristas
            if all(u in subset or v in subset for u, v in edges):
                return k
    return n

# --- SOLUCIÓN MEJORADA: HEURÍSTICA GREEDY ---
# Complejidad: O(m * log n)
def vertex_cover_greedy(nodes, edges):
    cover_size = 0
    remaining_edges = [list(e) for e in edges]
    
    while remaining_edges:
        # Contar el grado de cada nodo en las aristas restantes
        counts = {}
        for u, v in remaining_edges:
            counts[u] = counts.get(u, 0) + 1
            counts[v] = counts.get(v, 0) + 1
        
        # Seleccionar el nodo con el grado máximo
        best_node = max(counts, key=counts.get)
        cover_size += 1
        
        # Eliminar las aristas que ya están cubiertas
        remaining_edges = [e for e in remaining_edges if best_node not in e]
        
    return cover_size

# --- PROTOCOLO DE PRUEBAS ---
def run_scalability_test():
    print(f"{'Nodos':<10} {'T. Bruta (us)':<20} {'T. Greedy (us)':<20}")
    print("-" * 50)

    # Probamos de 5 en 5 para observar el crecimiento exponencial
    for n in range(5, 26, 5):
        nodes = list(range(n))
        # Generar un Grafo Ciclo: cada nodo conectado al siguiente
        edges = [(i, (i + 1) % n) for i in range(n)]

        # Medir Fuerza Bruta
        start_brute = time.perf_counter()
        vertex_cover_brute_force(nodes, edges)
        end_brute = time.perf_counter()
        t_brute = int((end_brute - start_brute) * 1_000_000)

        # Medir Greedy
        start_greedy = time.perf_counter()
        vertex_cover_greedy(nodes, edges)
        end_greedy = time.perf_counter()
        t_greedy = int((end_greedy - start_greedy) * 1_000_000)

        print(f"{n:<10} {t_brute:<20} {t_greedy:<20}")

if __name__ == "__main__":
    run_scalability_test()