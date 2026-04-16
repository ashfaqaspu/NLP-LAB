# Experiment 6: Similarity Measures

from sklearn.feature_extraction.text import CountVectorizer
from sklearn.metrics.pairwise import cosine_similarity
import numpy as np

# Documents
docs = [
    "shipment of gold damaged in a fire",
    "delivery of silver arrived in a silver truck",
    "shipment of gold arrived in a truck",
    "precious silver and gold arrived in a wooden truck",
    "the arrival of gold and silver shipment is delayed"
]

# Query
query = "gold silver truck"

# Vectorization
vectorizer = CountVectorizer()
all_docs = docs + [query]

X = vectorizer.fit_transform(all_docs)

# Separate
doc_vectors = X[:-1].toarray()
query_vector = X[-1].toarray()

# -----------------------------
# 1. Euclidean Distance
# -----------------------------
euclidean = np.linalg.norm(doc_vectors - query_vector, axis=1)
eu_ranked = np.argsort(euclidean)

# -----------------------------
# 2. Manhattan Distance
# -----------------------------
manhattan = np.sum(np.abs(doc_vectors - query_vector), axis=1)
man_ranked = np.argsort(manhattan)

# -----------------------------
# 3. Cosine Similarity
# -----------------------------
cosine = cosine_similarity(query_vector, doc_vectors)[0]
cos_ranked = np.argsort(cosine)[::-1]

# -----------------------------
# Output
# -----------------------------
outputs = [
    ("Euclidean Distance", euclidean, eu_ranked),
    ("Manhattan Distance", manhattan, man_ranked),
    ("Cosine Similarity", cosine, cos_ranked)
]

for name, scores, ranked in outputs:
    print(f"\n{name}:")
    for idx in ranked:
        print(f"Doc {idx+1}: {scores[idx]:.4f}")

    print("Top 2 Documents:", ranked[0]+1, ranked[1]+1)