#!/usr/bin/env python3
"""Ищет свесы в STL, которые не напечатать без поддержек.

Свес — грань, смотрящая вниз круче заданного угла (по умолчанию 45° от
вертикали), и не лежащая на столе. Соседние такие грани объединяются в
«места»; мелкие (меньше --min-area мм²) отбрасываются. Короткие мосты
(горизонтальный потолок, у которого обе опоры ближе --bridge мм) тоже
отбрасываются — их принтер протягивает.

  python3 check_overhangs.py base.stl lid.stl
  python3 check_overhangs.py --angle 50 --min-area 4 base.stl

Без numpy, только стандартная библиотека. Единицы — как в STL (обычно мм).
"""
import argparse
import math
import struct
import sys
from collections import defaultdict


def read_stl(path):
    data = open(path, "rb").read()
    tris = []
    if len(data) >= 84:
        n = struct.unpack_from("<I", data, 80)[0]
        if 84 + n * 50 == len(data):
            for k in range(n):
                v = struct.unpack_from("<12f", data, 84 + k * 50)
                tris.append((v[3:6], v[6:9], v[9:12]))
            return tris
    text = data.decode("utf-8", "replace").split()
    pts = []
    for i, w in enumerate(text):
        if w == "vertex":
            pts.append(tuple(float(x) for x in text[i + 1:i + 4]))
    return [tuple(pts[i:i + 3]) for i in range(0, len(pts) - 2, 3)]


def sub(a, b): return (a[0] - b[0], a[1] - b[1], a[2] - b[2])
def cross(a, b): return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def analyse(path, angle, min_area, bridge, bed_eps):
    tris = read_stl(path)
    if not tris:
        print(f"{path}: пусто или не STL")
        return 1
    zmin = min(p[2] for t in tris for p in t)
    xs = [p[0] for t in tris for p in t]; ys = [p[1] for t in tris for p in t]; zs = [p[2] for t in tris for p in t]
    print(f"{path}: {len(tris)} треугольников, габарит "
          f"{max(xs)-min(xs):.1f} × {max(ys)-min(ys):.1f} × {max(zs)-min(zs):.1f}")
    limit = -math.sin(math.radians(angle))   # nz ниже этого — свес
    bad = []
    for idx, (a, b, c) in enumerate(tris):
        n = cross(sub(b, a), sub(c, a))
        ln = math.sqrt(n[0] ** 2 + n[1] ** 2 + n[2] ** 2)
        if ln == 0:
            continue
        nz = n[2] / ln
        if nz >= limit:
            continue
        if max(a[2], b[2], c[2]) <= zmin + bed_eps:
            continue  # лежит на столе
        bad.append((idx, ln / 2, nz))

    # склеиваем соседей по общим вершинам
    key = lambda p: (round(p[0], 3), round(p[1], 3), round(p[2], 3))
    vert = defaultdict(list)
    for j, (idx, _, _) in enumerate(bad):
        for p in tris[idx]:
            vert[key(p)].append(j)
    parent = list(range(len(bad)))

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    for lst in vert.values():
        for j in lst[1:]:
            parent[find(j)] = find(lst[0])
    groups = defaultdict(list)
    for j in range(len(bad)):
        groups[find(j)].append(j)

    spots = []
    for g in groups.values():
        area = sum(bad[j][1] for j in g)
        if area < min_area:
            continue
        pts = [p for j in g for p in tris[bad[j][0]]]
        lo = [min(p[i] for p in pts) for i in range(3)]
        hi = [max(p[i] for p in pts) for i in range(3)]
        flat = all(bad[j][2] < -0.999 for j in g)
        span = min(hi[0] - lo[0], hi[1] - lo[1])
        if flat and span <= bridge:
            continue  # короткий мост
        worst = math.degrees(math.asin(min(1.0, -min(bad[j][2] for j in g))))
        spots.append((area, lo, hi, worst, flat))

    spots.sort(key=lambda s: -s[0])
    if not spots:
        print("  свесов нет — печатается без поддержек ✔")
        return 0
    print(f"  мест со свесами: {len(spots)}")
    for k, (area, lo, hi, worst, flat) in enumerate(spots, 1):
        kind = "горизонтальный потолок" if flat else f"наклон до {worst:.0f}° от вертикали"
        print(f"  {k}. {area:7.1f} мм²  {kind}; X {lo[0]:.1f}…{hi[0]:.1f}  "
              f"Y {lo[1]:.1f}…{hi[1]:.1f}  Z {lo[2]:.1f}…{hi[2]:.1f}")
    return 2


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("stl", nargs="+")
    ap.add_argument("--angle", type=float, default=45, help="допустимый свес от вертикали, ° (45)")
    ap.add_argument("--min-area", type=float, default=2.0, help="игнорировать места меньше, мм² (2)")
    ap.add_argument("--bridge", type=float, default=10.0, help="мост до такой длины печатается, мм (10)")
    ap.add_argument("--bed", type=float, default=0.05, help="допуск «лежит на столе», мм")
    a = ap.parse_args()
    rc = 0
    for p in a.stl:
        rc = max(rc, analyse(p, a.angle, a.min_area, a.bridge, a.bed))
    sys.exit(rc)


if __name__ == "__main__":
    main()
