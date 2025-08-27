#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAXQ = 1e5;
const int MAXC = 4 * MAXQ;

int coords[MAXC];
int coordCount = 0;
int types[MAXQ], lefts[MAXQ], rights[MAXQ], heights[MAXQ];
int inputCount = 0;

struct SegmentTree {
    int n;
    int tree[4 * MAXC];

    void init(int size) {
        n = size;
        for (int i = 0; i < 4 * n; i++) tree[i] = 0;
    }

    void update(int idx, int start, int end, int l, int r, int val) {
        if (r < start || l > end) return;
        if (start == end) {
            if (tree[idx] < val) tree[idx] = val;
            return;
        }
        int mid = (start + end) / 2;
        update(2 * idx, start, mid, l, r, val);
        update(2 * idx + 1, mid + 1, end, l, r, val);
        tree[idx] = max(tree[2 * idx], tree[2 * idx + 1]);
    }

    int query(int idx, int start, int end, int pos) {
        if (start == end) return tree[idx];
        int mid = (start + end) / 2;
        if (pos <= mid) return query(2 * idx, start, mid, pos);
        else return query(2 * idx + 1, mid + 1, end, pos);
    }
};

SegmentTree segTree;

void print_coord() {
    int prevHeight = 0;
    for (int pos = 0; pos < coordCount; pos++) {
        int h = segTree.query(1, 0, coordCount - 1, pos);
        if (h != prevHeight) {
            cout << coords[pos] << " " << h << "\n";
            prevHeight = h;
        }
    }
}

int get_coord(int x) {
    int l = 0, r = coordCount - 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (coords[mid] == x) return mid;
        if (coords[mid] < x) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}

void QS(int arr[], int l, int r) {
    if (l >= r) return;
    int pivotIdx = l + rand() % (r - l + 1);
    int pivot = arr[pivotIdx];
    int tmp = arr[pivotIdx]; arr[pivotIdx] = arr[r]; arr[r] = tmp;
    int i = l;
    for (int j = l; j < r; j++) {
        if (arr[j] < pivot) {
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
            i++;
        }
    }
    int t = arr[i]; arr[i] = arr[r]; arr[r] = t;
    QS(arr, l, i - 1);
    QS(arr, i + 1, r);
}

void comp_coord(int arr[], int &n) {
    QS(arr, 0, n - 1);
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0 || arr[i] != arr[i - 1]) {
            arr[m++] = arr[i];
        }
    }
    n = m;
}

void read_ip(int &q) {
    cin >> q;
    for (int i = 0; i < q; i++) {
        cin >> types[i];
        if (types[i] == 0) {
            cin >> lefts[inputCount] >> rights[inputCount] >> heights[inputCount];
            coords[coordCount++] = lefts[inputCount];
            coords[coordCount++] = rights[inputCount];
            inputCount++;
        }
    }
}

void processQueries(int q) {
    segTree.init(coordCount);
    int idx = 0;
    for (int i = 0; i < q; i++) {
        if (types[i] == 0) {
            int l = get_coord(lefts[idx]);
            int r = get_coord(rights[idx]);
            if (l < r) {
                r--;
                segTree.update(1, 0, coordCount - 1, l, r, heights[idx]);
            }
            idx++;
        } else {
            if (coordCount > 0) {
                print_coord();
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    srand(time(0));

    int q;
    read_ip(q);
    comp_coord(coords, coordCount);
    processQueries(q);

    return 0;
}