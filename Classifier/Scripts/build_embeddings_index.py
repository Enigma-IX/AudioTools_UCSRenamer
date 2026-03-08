#!/usr/bin/env python3
"""Generate ucs_embeddings.bin from UCS CSV. Same format as EmbeddingIndex::BuildFromCsv."""

import csv
import struct
import math
import os

INDEX_MAGIC = 0x55435349  # "UCSI"
EMBEDDING_DIM = 384


def parse_csv_line(line):
    """Parse CSV line handling quoted fields."""
    import io
    reader = csv.reader(io.StringIO(line))
    return next(reader)


def to_embedding_text(cat):
    """Match UcsCategory::ToEmbeddingText()."""
    label = f"{cat['category']}-{cat['subCategory']}"
    text = f"{cat['catId']} - {label}: {cat['explanation']}"
    if cat['synonyms']:
        truncated = cat['synonyms'][:200] + "..." if len(cat['synonyms']) > 200 else cat['synonyms']
        text += f". Synonyms: {truncated}"
    return text


def hash_embed(text, dim):
    """Hash-based pseudo-embedding, same as C++ fallback."""
    h = 0
    for c in text:
        h = (h * 31 + ord(c)) & 0xFFFFFFFF  # Keep 32-bit to match C++ size_t behavior
    vec = [math.sin((h + d) * 0.1) * 0.1 for d in range(dim)]
    norm = math.sqrt(sum(v * v for v in vec))
    if norm > 1e-6:
        vec = [v / norm for v in vec]
    return vec


def build_index(csv_path: str, output_path: str) -> bool:
    categories = []
    with open(csv_path, "r", encoding="utf-8") as f:
        reader = csv.reader(f)
        for i, row in enumerate(reader):
            if i < 4 or len(row) < 6:
                continue
            cat = {
                "category": row[0].strip(),
                "subCategory": row[1].strip(),
                "catId": row[2].strip(),
                "catShort": row[3].strip(),
                "explanation": row[4].strip(),
                "synonyms": row[5].strip(),
            }
            if cat["catId"]:
                categories.append(cat)

    if not categories:
        return False

    n = len(categories)
    with open(output_path, "wb") as f:
        # Header: numCategories, dim, magic (all uint32)
        f.write(struct.pack("<III", n, EMBEDDING_DIM, INDEX_MAGIC))

        for cat in categories:
            cat_id = cat["catId"].encode("utf-8")[:31].ljust(32, b"\x00")
            label = (cat["category"] + "-" + cat["subCategory"]).encode("utf-8")[:127].ljust(128, b"\x00")
            f.write(cat_id[:32])
            f.write(label[:128])

            text = to_embedding_text(cat)
            vec = hash_embed(text, EMBEDDING_DIM)
            f.write(struct.pack(f"<{EMBEDDING_DIM}f", *vec))

    return True


def main():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    data_dir = os.path.join(script_dir, "..", "Data")
    csv_path = os.path.join(data_dir, "UCS v8.2.1 - UCS v8.2.1.csv")
    output_path = os.path.join(data_dir, "ucs_embeddings.bin")

    if not os.path.exists(csv_path):
        print(f"Error: CSV not found at {csv_path}")
        return 1

    if build_index(csv_path, output_path):
        print(f"Created {output_path}")
        return 0
    print("Failed to build index")
    return 1


if __name__ == "__main__":
    exit(main())
