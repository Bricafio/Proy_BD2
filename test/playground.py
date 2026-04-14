import hnsw
import numpy as np

# declaración completa: HNSW(dimension, layer_candidates, avg_connections, level_factor)
index = hnsw.create(dimension=2)

for x in range(10):
    vec = np.random.uniform(0, 1000, size=2).astype(np.float64)
    index.insert(vec)

index.print()
print(hnsw.__file__)

query = np.random.uniform(0, 1000, size=2).astype(np.float64)
results = index.searchKNN(query, k_neighbors=3)

print(f"Query: {query}")
for i, coords in enumerate(results):
    print(f"[KNN {i}]: {coords}")