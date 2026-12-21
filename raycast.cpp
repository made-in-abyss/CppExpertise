#include <bits/stdc++.h>
#define NOMINMAX
#include <windows.h>
using namespace std;

constexpr double max_step = 0.01;
constexpr double spread = 1;
constexpr double max_range = 6.0;
constexpr double span = 40;
constexpr double air_time = 0.6;
constexpr double jump_speed_mult = 1.2;

constexpr int MAP_H = 20;
constexpr int MAP_W = 20;

static double pos_x = 1.5;
static double pos_y = 1.5;
static double bound_x = static_cast<double>(MAP_W);
static double bound_y = static_cast<double>(MAP_H);

static int map_2d[MAP_H][MAP_W] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,1},
    {1,0,1,1,0,0,1,0,1,1,1,0,0,1,0,1,1,1,0,1},
    {1,0,1,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,1},
    {1,0,0,0,1,1,1,0,0,0,1,1,1,0,0,0,0,1,0,1},
    {1,0,1,0,1,0,0,0,0,0,0,0,1,0,1,1,0,1,0,1},
    {1,0,1,0,0,0,1,1,0,1,0,0,0,0,1,0,0,0,0,1},
    {1,0,0,0,1,0,0,0,0,1,0,1,1,0,0,0,1,1,0,1},
    {1,1,1,0,1,0,1,0,0,0,0,1,0,0,1,0,0,1,0,1},
    {1,0,0,0,0,0,1,0,1,0,0,0,0,1,1,0,0,0,0,1},
    {1,0,1,1,1,0,0,0,1,0,1,0,0,0,0,0,1,1,0,1},
    {1,0,0,0,1,0,1,0,0,0,1,0,1,1,0,0,0,1,0,1},
    {1,0,1,0,0,0,1,0,1,0,0,0,1,0,0,1,0,0,0,1},
    {1,0,1,1,0,0,0,0,1,1,0,0,0,0,1,1,0,1,0,1},
    {1,0,0,0,0,1,1,0,0,0,0,1,0,0,0,0,0,1,0,1},
    {1,1,0,1,0,0,1,0,1,0,0,1,1,1,0,1,0,0,0,1},
    {1,0,0,1,1,0,0,0,1,0,0,0,0,0,0,1,1,1,0,1},
    {1,0,1,0,0,0,1,0,0,0,1,1,0,1,0,0,0,0,0,1},
    {1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,1,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

static bool within_bound(const double& x, const double& y) {
    return (x >= 0.0 and x < bound_x and y >= 0.0 and y < bound_y);
}

static pair<int, int> snap(const double& x, const double& y) {
    return {static_cast<int>(x), static_cast<int>(y)};
}

static double distance(const double& x, const double& y, const double& dx, const double& dy) {
    return sqrt((dx-x)*(dx-x) + (dy-y)*(dy-y));
}

static double conv(const double& angle) {
    return angle * M_PI / 180.0;
}

static pair<double, bool> raycast(const double& x, const double& y, const double& deg) {
    const double rad = conv(deg);
    const double dx = cos(rad) *max_step;
    const double dy = sin(rad) *max_step;
    double px = x, py = y;
    while (within_bound(px, py) and distance(x, y, px, py)<=max_range) {
        const pair<int, int> grid = snap(px, py);
        if (map_2d[grid.second][grid.first] == 1) {
            return {distance(x, y, px, py), true};
        }
        px +=dx;
        py +=dy;
    }
    return {distance(x, y, px, py), false};
}

static double monster_x = 18.5;
static double monster_y = 18.5;
static double monster_tx = 18.5;
static double monster_ty = 18.5;
static double dijkstra_timer = 0.2;
static const double monster_speed = 2.15;
static const double catch_dist = 0.45;

struct Node{
    int d,x,y;
    bool operator<(const Node& other)const{
        return d>other.d;
    }
};

static pair<int, int> dijkstra_next_step(int sx, int sy, int tx, int ty) {
    if (within_bound(sx,sy)==false) return {sx, sy};
    if (within_bound(tx,ty)==false) return {sx, sy};
    if (sx == tx and sy == ty) return {sx, sy};
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    int dist[MAP_H][MAP_W];
    pair<int, int> parent[MAP_H][MAP_W];
    for (int i = 0; i < MAP_H; i++) {
        for (int j = 0; j < MAP_W; j++) {
            dist[i][j] = 1e9;
            parent[i][j] = {-1, -1};
        }
    }

    priority_queue<Node> pq;
    dist[sy][sx] = 0;
    pq.push({0, sx, sy});
    while (not pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        if (cur.d > dist[cur.y][cur.x]) continue;
        if (cur.x == tx and cur.y == ty) break;

        for (int k = 0; k < 4; k++) {
            int nx = cur.x +dx[k];
            int ny = cur.y +dy[k];
            if (within_bound(nx,ny)==false) continue;
            if (map_2d[ny][nx] == 1) continue;
            int nd = cur.d + 1;
            if (nd < dist[ny][nx]) {
                dist[ny][nx] = nd;
                parent[ny][nx] = {cur.x, cur.y};
                pq.push({nd, nx, ny});
            }
        }
    }

    if (parent[ty][tx].first == -1) return {sx, sy};

    int cx = tx, cy = ty;
    while (not (parent[cy][cx].first == sx and parent[cy][cx].second == sy)) {
        auto p = parent[cy][cx];
        cx = p.first;
        cy = p.second;
    }
    return {cx, cy};
}

static void render(double angle, double jump_offset) {
    const int SW = 200, SH = 50;
    const int cam_shift = static_cast<int>(jump_offset * 8.0);
    const int horizon = max(0, 31 + cam_shift);
    vector<string> screen(SH, string(SW, ' '));
    vector<double> zbuf(SW, max_range + 1.0);

    for (int col = 0; col <SW; col++) {
        double ray_deg = angle - span + (2.0 * span) * col / (SW - 1);
        auto hit = raycast(pos_x, pos_y, ray_deg);

        if (not hit.second) {
            for (int row = horizon; row < SH; row++) screen[row][col] = ' ';
            continue;
        }
        double dist = hit.first;
        if (dist < 0.05) dist = 0.05;
        zbuf[col] = dist;

        int wall_h = min(SH, static_cast<int>(SH / dist));
        int top = (SH - wall_h) / 2 + cam_shift;
        int bot = top + wall_h;

        const string ramp = "@#%&$*=+;~:-,. ";
        double t = dist /max_range;
        int idx = min(static_cast<int>(ramp.size()) - 1, max(0, static_cast<int>(t * ramp.size())));
        char ch = ramp[idx];
        for (int row = 0; row < SH; row++) {
            if (row >= top and row < bot) screen[row][col] = ch;
            else if (row >= bot) screen[row][col] = ' ';
        }
    }

    double mdx = monster_x - pos_x;
    double mdy = monster_y - pos_y;
    double mdist = distance(pos_x, pos_y, monster_x, monster_y);

    if (mdist > 0.1 and mdist <= max_range) {
        double m_deg = atan2(mdy, mdx) * 180.0 / M_PI;
        double rel = m_deg - angle;
        while (rel > 180.0) rel -= 360.0;
        while (rel < -180.0) rel += 360.0;
        //monster render thingy
        if (abs(rel) < span + 15.0) {
            int m_col = static_cast<int>(((rel + span) / (2.0 * span)) * (SW - 1));
            int m_h = min(SH, static_cast<int>(SH / mdist));
            int m_w = max(2, m_h);
            int m_top = (SH - m_h) / 2 + cam_shift;
            int m_bot = m_top + m_h;
            int m_left = m_col - m_w / 2;
            int m_right = m_left + m_w;
            //eye
            char body = (mdist < 2.5) ? 'M' : (mdist < 4.5 ? 'X':':');
            int eye_row =m_top + m_h / 3;
            int left_eye =m_left + m_w / 3;
            int right_eye =m_left + (2 * m_w) / 3;
            int eye_r = max(0, m_h / 18);

            for (int col = max(0, m_left); col < min(SW, m_right); col++) {
                if (mdist >= zbuf[col]) continue;
                for (int row = max(0, m_top); row < min(SH, m_bot); row++) {
                    bool is_eye = (abs(row - eye_row) <= eye_r) and
                                  (abs(col - left_eye) <= eye_r or abs(col - right_eye) <= eye_r);
                    screen[row][col] = is_eye ? ' ' : body;
                }
            }
        }
    }

    cout << "\033[H";
    for (int row = 0; row < SH; row++) {
        cout << screen[row] << "\n";
    }
}

int main() {
    cout << "\033[2J";
    HWND hwnd = GetConsoleWindow();
    const int cx = GetSystemMetrics(SM_CXSCREEN) / 2;
    const int cy = GetSystemMetrics(SM_CYSCREEN) / 2;
    SetCursorPos(cx, cy);

    double move_speed = 2.0;
    const double mouse_sens = 0.175;
    double angle = 0.0;

    bool is_jumping = false;
    double jump_t = 0.0;
    double jump_vx = 0.0;
    double jump_vy = 0.0;
    double stacks = 0.0;
    double jump_offset = 0.0;

    render(angle, jump_offset);
    auto last = chrono::steady_clock::now();
    auto last_land = chrono::steady_clock::now();
    while (true) {
        auto now = chrono::steady_clock::now();
        double dt = chrono::duration<double>(now-last).count();
        last = now;
        if (dt > 0.1) dt = 0.1;
        if ((GetAsyncKeyState('Q') & 0x8000) or (GetAsyncKeyState(VK_ESCAPE) & 0x8000)) break;

        if (GetForegroundWindow() != hwnd) {
            Sleep(16);
            continue;
        }
        bool moved = false;

        POINT cur;
        GetCursorPos(&cur);
        int delta_x = cur.x -cx;
        if (delta_x != 0) {
            angle += delta_x * mouse_sens;
            while (angle < 0.0) angle +=360.0;
            while (angle >= 360.0) angle -=360.0;
            SetCursorPos(cx, cy);
            moved = true;
        }

        double fx = cos(conv(angle));
        double fy = sin(conv(angle));
        double rx = -fy;
        double ry = fx;

        double mx = 0.0, my = 0.0;
        if (GetAsyncKeyState('W') & 0x8000) {mx += fx; my += fy;}
        if (GetAsyncKeyState('S') & 0x8000) {mx -= fx; my -= fy;}
        if (GetAsyncKeyState('D') & 0x8000) {mx += rx; my += ry;}
        if (GetAsyncKeyState('A') & 0x8000) {mx -= rx; my -= ry;}

        if ((GetAsyncKeyState(VK_SPACE) & 0x8000) and not is_jumping) {
            is_jumping = true;
            jump_t = 0.0;
            jump_vx = mx;
            jump_vy = my;
        }



        if (is_jumping) {
            jump_t += dt;
            double u = jump_t /air_time;
            if (u >= 1.0) {
                is_jumping = false;
                jump_t = 0.0;
                jump_offset = 0.0;
                jump_vx = 0.0;
                jump_vy = 0.0;
                move_speed=2.0;
                double dt2 = chrono::duration<double>(now-last_land).count();
                last_land = now;
                if (dt2<=1.0) stacks++;
                else stacks=0;
            } else {
                jump_offset = 4.0 * u *(1.0-u);
                mx = jump_vx;
                my = jump_vy;
                move_speed = 2.25+stacks*0.1;
            }
            moved = true;
        }

        double mlen = sqrt(mx * mx + my * my);
        if (mlen > 0.0) {
            mx = (mx / mlen) * move_speed *dt;
            my = (my / mlen) * move_speed *dt;
            double nx = pos_x + mx;
            auto gx = snap(nx, pos_y);
            if (within_bound(nx, pos_y) and map_2d[gx.second][gx.first] == 0) {
                pos_x = nx;
                moved = true;
            }
            double ny = pos_y +my;
            auto gy = snap(pos_x, ny);
            if (within_bound(pos_x, ny) and map_2d[gy.second][gy.first] == 0) {
                pos_y = ny;
                moved = true;
            }
        }
        dijkstra_timer += dt;
        if (dijkstra_timer >= 0.2) {
            dijkstra_timer = 0.0;
            auto mg = snap(monster_x,monster_y);
            auto pg = snap(pos_x,pos_y);
            if (mg.first == pg.first and mg.second == pg.second) {
                monster_tx = pos_x;
                monster_ty = pos_y;
            } else {
                auto nxt =dijkstra_next_step(mg.first, mg.second, pg.first, pg.second);
                monster_tx = nxt.first +0.5;
                monster_ty = nxt.second +0.5;
            }
        }

        double to_x = monster_tx-monster_x;
        double to_y = monster_ty-monster_y;
        double tlen = sqrt(to_x * to_x + to_y * to_y);
        if (tlen > 0.01) {
            double step_m = min(tlen, monster_speed*dt);
            double mx_next = monster_x + (to_x / tlen) *step_m;
            double my_next = monster_y + (to_y / tlen) *step_m;

            auto mgx = snap(mx_next, monster_y);
            if (within_bound(mx_next, monster_y) and map_2d[mgx.second][mgx.first] == 0) {
                monster_x = mx_next;
            }
            auto mgy = snap(monster_x, my_next);
            if (within_bound(monster_x, my_next) and map_2d[mgy.second][mgy.first] == 0) {
                monster_y = my_next;
            }
            if (distance(pos_x, pos_y, monster_x, monster_y) <= max_range) moved = true;
        }

        if (distance(pos_x, pos_y, monster_x, monster_y)<catch_dist) {
            exit(0);
        }

        if (moved) render(angle, jump_offset);
        Sleep(10);
    }
    exit(0);
}