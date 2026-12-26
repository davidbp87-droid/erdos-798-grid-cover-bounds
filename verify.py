"""Independent verifier (pure stdlib) for #798 grid-cover witnesses.
For each witness file: lines through pairs of chosen points must cover
every point of the m x m grid {0..m-1}^2. Negative control included."""
import json, itertools, sys, glob

def covered(m, pts):
    cov = set()
    for p, q in itertools.combinations(pts, 2):
        for x in range(m):
            for y in range(m):
                if (x - p[0]) * (q[1] - p[1]) == (y - p[1]) * (q[0] - p[0]):
                    cov.add((x, y))
    return cov

if __name__ == "__main__":
    files = sys.argv[1:] or sorted(glob.glob("witness798_*.json"))
    assert files
    for fn in files:
        d = json.load(open(fn)); m = d["m"]; pts = [tuple(p) for p in d["chosen"]]
        assert len(set(pts)) == len(pts)
        assert all(0 <= x < m and 0 <= y < m for x, y in pts)
        cov = covered(m, pts)
        assert len(cov) == m * m, f"{fn}: covered {len(cov)}/{m*m}"
        print(f"PASS {fn}: m={m} t={len(pts)} covers all {m*m} points")
        cov2 = covered(m, pts[1:])
        print(f"  control without first point: covered {len(cov2)}/{m*m}")
    # Negative control: 3 points cannot cover 4x4 grid corners etc.
    assert len(covered(4, [(0, 0), (0, 3), (3, 0)])) < 16
    print("PASS negative control rejected: 3 points on 4x4")
