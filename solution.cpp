#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9;
const int MAXN = 200005;

struct Point {
    int x, y;
};

int N;
Point pts[MAXN];
int ymax_arr[MAXN];
int ymin_arr[MAXN];

int tree_suf[MAXN];
void update_suf_min(int y) {
    int idx = N - y + 1;
    for (; idx <= N; idx += idx & -idx) {
        tree_suf[idx] = min(tree_suf[idx], y);
    }
}
int query_suf_min(int y) {
    int idx = N - y;
    int res = N + 1;
    for (; idx > 0; idx -= idx & -idx) {
        res = min(res, tree_suf[idx]);
    }
    return res;
}
void clear_suf_min(int y) {
    int idx = N - y + 1;
    for (; idx <= N; idx += idx & -idx) {
        tree_suf[idx] = N + 1;
    }
}

int tree_pref[MAXN];
void update_pref_max(int y) {
    for (int idx = y; idx <= N; idx += idx & -idx) {
        tree_pref[idx] = max(tree_pref[idx], y);
    }
}
int query_pref_max(int y) {
    int res = 0;
    for (int idx = y - 1; idx > 0; idx -= idx & -idx) {
        res = max(res, tree_pref[idx]);
    }
    return res;
}
void clear_pref_max(int y) {
    for (int idx = y; idx <= N; idx += idx & -idx) {
        tree_pref[idx] = 0;
    }
}

int tree_count[MAXN + 2];
void add_point_suf(int y, int val) {
    int idx = (N + 1) - y + 1;
    for (; idx <= N + 1; idx += idx & -idx) {
        tree_count[idx] += val;
    }
}
int query_point_suf(int y) {
    if (y > N + 1) return 0;
    int idx = (N + 1) - y + 1;
    int res = 0;
    for (; idx > 0; idx -= idx & -idx) {
        res += tree_count[idx];
    }
    return res;
}

struct Event {
    int x_val;
    int type;
    int y_val;
    int sign;
    bool operator<(const Event& other) const {
        return x_val < other.x_val;
    }
};

long long solve(int l, int r) {
    if (l == r) return 0;
    int mid = l + (r - l) / 2;
    long long ans = solve(l, mid) + solve(mid + 1, r);
    
    for (int i = mid; i >= l; --i) {
        ymax_arr[i] = query_suf_min(pts[i].y);
        update_suf_min(pts[i].y);
    }
    for (int i = mid; i >= l; --i) {
        clear_suf_min(pts[i].y);
    }
    
    for (int j = mid + 1; j <= r; ++j) {
        ymin_arr[j] = query_pref_max(pts[j].y);
        update_pref_max(pts[j].y);
    }
    for (int j = mid + 1; j <= r; ++j) {
        clear_pref_max(pts[j].y);
    }
    
    vector<Event> events;
    events.reserve((mid - l + 1) + 2 * (r - mid));
    for (int i = l; i <= mid; ++i) {
        events.push_back({pts[i].y, 0, ymax_arr[i], 0});
    }
    for (int j = mid + 1; j <= r; ++j) {
        events.push_back({pts[j].y, 1, pts[j].y, 1});
        events.push_back({ymin_arr[j], 1, pts[j].y, -1});
    }
    
    sort(events.begin(), events.end());
    
    for (const auto& ev : events) {
        if (ev.type == 0) {
            add_point_suf(ev.y_val, 1);
        } else {
            ans += ev.sign * query_point_suf(ev.y_val + 1);
        }
    }
    
    for (const auto& ev : events) {
        if (ev.type == 0) {
            add_point_suf(ev.y_val, -1);
        }
    }
    
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    if (!(cin >> N)) return 0;
    vector<int> ys(N);
    for (int i = 1; i <= N; ++i) {
        cin >> pts[i].x >> pts[i].y;
        ys[i - 1] = pts[i].y;
    }
    
    sort(ys.begin(), ys.end());
    for (int i = 1; i <= N; ++i) {
        pts[i].y = lower_bound(ys.begin(), ys.end(), pts[i].y) - ys.begin() + 1;
    }
    
    sort(pts + 1, pts + N + 1, [](const Point& a, const Point& b) {
        return a.x < b.x;
    });
    
    for (int i = 1; i <= N; ++i) {
        tree_suf[i] = N + 1;
    }
    
    cout << solve(1, N) << endl;
    return 0;
}
