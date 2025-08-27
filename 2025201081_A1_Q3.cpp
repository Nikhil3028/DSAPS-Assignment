#include <iostream>
#include <algorithm>  // Only for sort, you can replace with your own if needed

using namespace std;

const int MAXQ = 200000; // upper bound for number of unique points (approx 2*q)
const int INF = 0;

// Globals for coordinate compression
int coords[MAXQ];   // Store coordinates for compression
int coordCount = 0;

// Function to do coordinate compression
int compressCoordinate(int x) {
    // Binary search or linear (if small) in coords array
    int low = 0, high = coordCount - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (coords[mid] == x) return mid;
        else if (coords[mid] < x) low = mid + 1;
        else high = mid - 1;
    }
    return -1; // should not happen if x is always inserted before compressing
}

// Segment tree with lazy propagation for max range updates
struct SegmentTree {
    int n;
    int tree[4 * MAXQ];
    int lazy[4 * MAXQ];

    void init(int size) {
        n = size;
        for (int i = 0; i < 4 * n; i++) {
            tree[i] = 0;
            lazy[i] = 0;
        }
    }

    void push(int idx, int start, int end) {
        if (lazy[idx] != 0) {
            tree[idx] = max(tree[idx], lazy[idx]);
            if (start != end) {
                lazy[2*idx] = max(lazy[2*idx], lazy[idx]);
                lazy[2*idx+1] = max(lazy[2*idx+1], lazy[idx]);
            }
            lazy[idx] = 0;
        }
    }

    void update(int idx, int start, int end, int l, int r, int val) {
        push(idx, start, end);
        if (r < start || l > end) return;
        if (l <= start && end <= r) {
            lazy[idx] = max(lazy[idx], val);
            push(idx, start, end);
            return;
        }
        int mid = (start + end) / 2;
        update(2*idx, start, mid, l, r, val);
        update(2*idx+1, mid+1, end, l, r, val);
        tree[idx] = max(tree[2*idx], tree[2*idx+1]);
    }

    int query(int idx, int start, int end, int pos) {
        push(idx, start, end);
        if (start == end) return tree[idx];
        int mid = (start + end) / 2;
        if (pos <= mid) return query(2*idx, start, mid, pos);
        else return query(2*idx+1, mid+1, end, pos);
    }
};

SegmentTree segTree;

// Input and processing
int q; // number of queries

// Store queries to process coordinate compression first
struct Query {
    int type;
    int left, right, height;
} queries[MAXQ];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> q;

    // Read and store queries + collect coordinates
    coordCount = 0;
    for (int i = 0; i < q; i++) {
        int t; cin >> t;
        queries[i].type = t;
        if (t == 0) {
            cin >> queries[i].left >> queries[i].right >> queries[i].height;
            coords[coordCount++] = queries[i].left;
            coords[coordCount++] = queries[i].right;
        }
    }

    // Coordinate compression preparation
    sort(coords, coords + coordCount);
    // Remove duplicates (can implement custom unique)
    int newCount = 0;
    for (int i = 0; i < coordCount; i++) {
        if (i == 0 || coords[i] != coords[i-1]) {
            coords[newCount++] = coords[i];
        }
    }
    coordCount = newCount;

    // Initialize segment tree with compressed coordinate size -1 for zero indexing
    segTree.init(coordCount);

    // Process queries
    for (int i = 0; i < q; i++) {
        if (queries[i].type == 0) {
            // Update
            int l = compressCoordinate(queries[i].left);
            int r = compressCoordinate(queries[i].right) - 1; // exclusive range -> inclusive
            segTree.update(1, 0, coordCount - 1, l, r, queries[i].height);
        } else {
            // Silhouette Query: Output points where height changes
            int prevHeight = 0;
            for (int pos = 0; pos < coordCount; pos++) {
                int h = segTree.query(1, 0, coordCount - 1, pos);
                if (h != prevHeight) {
                    cout << coords[pos] << " " << h << "\n";
                    prevHeight = h;
                }
            }
        }
    }

    return 0;
}
