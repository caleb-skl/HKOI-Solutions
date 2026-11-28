# IOI 2013 "Art Class" (HKOI version) -- output-only task.
# The 1,000 paintings and the 9 examples per style live in the
# data file linked from the task page (IOI2013.zip); they are not
# part of this repository, so no classification result can be
# archived -- this script is a documented baseline classifier to
# run against that data.
#
# Method: for every image compute a feature vector of simple
# style statistics -- mean and spread of the RGB channels, a
# coarse colour histogram, the fraction of dark pixels, and an
# edge-density measure (mean absolute grayscale difference
# between neighbouring pixels). Each style is represented by the
# centroid of its 9 examples; a painting is labelled with the
# style whose centroid is nearest (features are z-scored using
# the example set). The page asks for three output files
# (style1.txt, style2.txt, style3.txt), each with 1,000 lines of
# integers 0-4; the script writes its predictions to all three.
#
# Usage: python3 solution.py <folder with example and painting
# PNGs> -- see classify_directory() for the expected layout.

import os
import sys

def features(path):
    from PIL import Image
    im = Image.open(path).convert("RGB")
    w, h = im.size
    px = im.load()
    sr = sg = sb = 0.0
    sr2 = sg2 = sb2 = 0.0
    hist = [0] * 12
    dark = 0
    step = max(1, min(w, h) // 64)
    for y in range(0, h, step):
        for x in range(0, w, step):
            r, g, b = px[x, y]
            sr += r; sg += g; sb += b
            sr2 += r * r; sg2 += g * g; sb2 += b * b
            hist[min(3, r // 64)] += 1
            hist[4 + min(3, g // 64)] += 1
            hist[8 + min(3, b // 64)] += 1
            if r + g + b < 180:
                dark += 1
    cnt = len(range(0, h, step)) * len(range(0, w, step))
    mean = [sr / cnt, sg / cnt, sb / cnt]
    var = [sr2 / cnt - mean[0] ** 2, sg2 / cnt - mean[1] ** 2,
           sb2 / cnt - mean[2] ** 2]
    hist = [v / (3.0 * cnt) for v in hist]
    gray = im.convert("L")
    gp = gray.load()
    diff = 0.0
    pairs = 0
    for y in range(0, h - step, step):
        for x in range(0, w - step, step):
            diff += abs(gp[x + step, y] - gp[x, y])
            diff += abs(gp[x, y + step] - gp[x, y])
            pairs += 2
    edge = (diff / pairs / 255.0) if pairs else 0.0
    return mean + var + hist + [dark / cnt, edge]

def classify_directory(root):
    """Expected layout: subfolders whose names contain 'style1'
    .. 'style4' (or 'example1' .. 'example4') holding the example
    paintings, and the paintings to classify as PNG files anywhere
    else under root. Returns the predicted style label (1-4) for
    each painting, in filename order."""
    examples = {1: [], 2: [], 3: [], 4: []}
    paintings = []
    for dirpath, _dirs, files in os.walk(root):
        for name in sorted(files):
            if not name.lower().endswith(".png"):
                continue
            p = os.path.join(dirpath, name)
            low = (dirpath + "/" + name).lower()
            placed = False
            for s in (1, 2, 3, 4):
                if f"style{s}" in low or f"example{s}" in low:
                    examples[s].append(p)
                    placed = True
                    break
            if not placed and "example" not in low:
                paintings.append(p)
    paintings.sort()
    ex_feats = {s: [features(p) for p in ps]
                for s, ps in examples.items() if ps}
    dim = len(next(iter(ex_feats.values()))[0])
    allf = [f for fs in ex_feats.values() for f in fs]
    mu = [sum(f[i] for f in allf) / len(allf) for i in range(dim)]
    sd = []
    for i in range(dim):
        v = sum((f[i] - mu[i]) ** 2 for f in allf) / len(allf)
        sd.append(v ** 0.5 or 1.0)
    def z(f):
        return [(f[i] - mu[i]) / sd[i] for i in range(dim)]
    centroids = {}
    for s, fs in ex_feats.items():
        zs = [z(f) for f in fs]
        centroids[s] = [sum(f[i] for f in zs) / len(zs)
                        for i in range(dim)]
    labels = []
    for p in paintings:
        fz = z(features(p))
        best = min(centroids,
                   key=lambda s: sum((fz[i] - centroids[s][i]) ** 2
                                     for i in range(dim)))
        labels.append(best)
    return labels

def main():
    if len(sys.argv) < 2:
        print("usage: solution.py <data folder>")
        return
    labels = classify_directory(sys.argv[1])
    for name in ("style1.txt", "style2.txt", "style3.txt"):
        with open(name, "w") as f:
            for lab in labels:
                f.write(str(lab) + "\n")
    print(f"wrote {len(labels)} predictions to style1.txt, "
          "style2.txt, style3.txt")

if __name__ == "__main__":
    main()
