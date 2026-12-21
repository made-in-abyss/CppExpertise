#ifndef CESS_ENGINE_HPP_INCLUDED
#define CESS_ENGINE_HPP_INCLUDED
#include <bits/stdc++.h>
#pragma once
///THIS IS THE MAIN ENGINE
///refer to the main.cpp for usage guide
//______    ___
//|        |   \    |
//|_____   |__ /    |
//|        |   \    |
//|        |    \   |
//|        |     \  |
//|        |      \ |_____


using namespace std;

inline vector<pair<int, int>> directional[7] = {
    {},
    {{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}}, // 1: king
    {{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}}, // 2: queen
    {{-1,0},{1,0},{0,-1},{0,1}},                             // 3: rook
    {{-1,-1},{-1,1},{1,-1},{1,1}},                           // 4: bishop
    {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}}, // 5: horse
    {}  // 6: pawn
};
inline float weight[9][9] = {
    {},
    {0.0f,  -0.1f, 0.0f, 0.1f, 0.1f, 0.1f, 0.1f, 0.0f, -0.1f},
    {0.0f,  0.0f, 0.1f, 0.2f, 0.2f, 0.2f, 0.2f, 0.1f, 0.0f},
    {0.0f,  0.1f, 0.2f, 0.3f, 0.4f, 0.4f, 0.3f, 0.2f, 0.1f},
    {0.0f,  0.1f, 0.2f, 0.4f, 0.5f, 0.5f, 0.4f, 0.2f, 0.1f},
    {0.0f,  0.1f, 0.2f, 0.4f, 0.5f, 0.5f, 0.4f, 0.2f, 0.1f},
    {0.0f,  0.1f, 0.2f, 0.3f, 0.4f, 0.4f, 0.3f, 0.2f, 0.1f},
    {0.0f,  0.0f, 0.1f, 0.2f, 0.2f, 0.2f, 0.2f, 0.1f, 0.0f},
    {0.0f,  -0.1f, 0.0f, 0.1f, 0.1f, 0.1f, 0.1f, 0.0f, -0.1f}
};
inline float type_val[7] = {0.0f,200.0f, 70.0f,50.0f,30.f,30.0f,10.f};
inline bool is_slide[7] = {false,  false,  true,   true,  true,    false,  false};
struct valid_move{
    int i,j;
    int u,v;
    float rating = 0.0f;
    void output() const{
        cout <<char('a'+j-1)<<i<<char('a'+v-1)<<u;
    }

    void translate(const string& notation) {
        string s;
        for (char c:notation) {
            if (isalnum(c)) s += tolower(c);
        }
        if (s.size()<4){i=j=u=v=-1; return;}
        j = s[0]-'a'+1;
        i = s[1]-'0';
        v = s[2]-'a'+1;
        u = s[3]-'0';
    }
};

inline bool comp_white(valid_move a, valid_move b){
    return a.rating>b.rating;
}

inline bool comp_black(valid_move a, valid_move b){
    return a.rating<b.rating;
}

class board{
private:
public:
    int s[9][9];
    int turn = 1;
    bool castle[2][2] = {{true, true}, {true, true}};//castle stuff
    int ep_i = -1, ep_j = -1;//enpassant
    int* operator[](int i) {return s[i];}
    const int* operator[](int i) const {return s[i];}
    board(){
        for (int i = 1;i<=8;i++){
            for (int j = 1;j<=8;j++) s[i][j] = 0;
        }
        for (int i = 1;i<=8;i++){
            s[2][i] = 6;
            s[7][i] = -6;
        }
        s[1][1] = 3; s[8][1] = -3;
        s[1][2] = 5; s[8][2] = -5;
        s[1][3] = 4; s[8][3] = -4;
        s[1][4] = 2; s[8][4] = -2;
        s[1][5] = 1; s[8][5] = -1;
        s[1][6] = 4; s[8][6] = -4;
        s[1][7] = 5; s[8][7] = -5;
        s[1][8] = 3; s[8][8] = -3;
    }
    board replicate(){
        return *this;
    }
    board assume_move(valid_move make){
        board future = replicate();
        int v = future[make.i][make.j];
        int type = abs(v);
        int side = (v > 0) ? 1:-1;
        int idx = (side == 1) ? 1:0;
        if (type == 6 and make.j != make.v and future[make.u][make.v] == 0) {
            future[make.i][make.v] = 0;
        }
        if (type == 1 and abs(make.v - make.j) == 2) {
            int r_from = (make.v>make.j) ?8:1;
            int r_to   = (make.v>make.j) ?6:4;
            future[make.i][r_to] = future[make.i][r_from];
            future[make.i][r_from] = 0;
        }
        future[make.u][make.v] = v;
        future[make.i][make.j] = 0;
        if (type == 6 and abs(make.u - make.i) == 2) {
            future.ep_i = (make.i + make.u)/2;
            future.ep_j = make.j;
        } else {
            future.ep_i = -1;
            future.ep_j = -1;
        }
        if (type == 1) {
            future.castle[idx][0] = false;
            future.castle[idx][1] = false;
        }
        if (make.i == 1 and make.j == 1) future.castle[1][0] = false;
        if (make.i == 1 and make.j == 8) future.castle[1][1] = false;
        if (make.i == 8 and make.j == 1) future.castle[0][0] = false;
        if (make.i == 8 and make.j == 8) future.castle[0][1] = false;
        if (make.u == 1 and make.v == 1) future.castle[1][0] = false;
        if (make.u == 1 and make.v == 8) future.castle[1][1] = false;
        if (make.u == 8 and make.v == 1) future.castle[0][0] = false;
        if (make.u == 8 and make.v == 8) future.castle[0][1] = false;
        future.turn*=-1;
        return future;
    }

    float rating(){
        float black_rating = 0.0f;
        float white_rating = 0.0f;
        float black_pieces = 0;
        float white_pieces = 0;
        for (int i =1;i<=8;i++){
            for(int j = 1;j<=8;j++){
                int type = abs(s[i][j]);
                if (s[i][j]>0){
                    if (type>=1) white_pieces+=1.0f;

                    if (type == 1)white_rating+=type_val[type]*(1.0f-weight[i][j]*0.25f);
                    else if (type == 6){
                        if (i==8) white_rating+=70.0f;
                        else white_rating+=type_val[type]*(1.0f+(float)i/10.0f+ weight[i][j]*0.25f);
                    }
                    else white_rating+=type_val[type]*(1.0f+(float)i/15.0f+weight[i][j]*0.25f);
                }
                else if (s[i][j]<0){
                    if (type>=1) black_pieces+=1.0f;

                    if (type == 1)black_rating+=type_val[type]*(1.0f-weight[i][j]*0.25f);
                    else if (type == 6){
                        if (i==1) black_rating+=70.f;
                        else black_rating+=type_val[type]*(1.0f+(8.0f-(float)i+1.0f)/10.0f + weight[i][j]*0.25f);
                    }
                    else black_rating+=type_val[type]*(1.0f+(8.0f-(float)i+1.0f)/15.0f+weight[i][j]*0.25f);
                }
            }
        }
        if (is_check(-1)==true)white_rating+=20.0f;
        if (is_check(1)==true)black_rating+=20.0f;
        float mvs1 = (float)count_attacking_squares(-1);
        float mvs2 = (float)count_attacking_squares(1);
        float ad_b = (mvs1/black_pieces)*10.0f;
        float ad_w = (mvs2/white_pieces)*10.0f;
        black_rating+= ad_b;
        white_rating+= ad_w;

        float sum = black_rating+white_rating;
        black_rating = black_rating/sum;
        white_rating = white_rating/sum;
        return white_rating-black_rating;
    }


    bool is_check(int side){
        for(int i = 1;i<=8;i++){
            for(int j =1;j<=8;j++){
                if (s[i][j]*side<=0) continue;
                int type = abs(s[i][j]);
                if (type == 1){
                    for (int t =1;t<=6;t++){
                        if (t == 6){
                            for (int dc : {-1, 1}) {
                                if (in_bounds(i + side, j + dc)
                                    and s[i+side][j+dc]*side <= 0
                                    and abs(s[i+side][j+dc])==6) return true;
                            }
                        }
                        else{
                            for (auto [dr, dc] : directional[t]) {
                                for (int r = i+dr, c=j+dc; in_bounds(r, c); r+= dr,c+= dc) {
                                    if(s[r][c]*side <= 0 and abs(s[r][c]) == t) return true;
                                    if (s[r][c] !=0 or is_slide[t] == false) break;
                                }
                            }
                        }
                    }
                return false;
                }
            }
        }
        return false;
    }

    bool in_bounds(int i,int j){
        return (i>=1 and i<=8 and j>=1 and j<=8);
    }

    bool test_move(valid_move pass,int side){
        if (in_bounds(pass.u,pass.v) == false) return false;
        board a = assume_move(pass);
        return !a.is_check(side);
    }
    float qs(board& cur, float alpha, float beta, int qdepth = 0) {
        float stand_pat = cur.rating();
        if (qdepth >= 6) return stand_pat;

        if (cur.turn == 1) {
            if (stand_pat >= beta)return beta;
            alpha = max(alpha,stand_pat);
        }
        else{
            if (stand_pat <= alpha)return alpha;
            beta = min(beta,stand_pat);
        }
        vector<valid_move> mvs = cur.get_all_moves(cur.turn);
        if (cur.turn == 1)sort(mvs.begin(), mvs.end(), comp_white);
        else sort(mvs.begin(), mvs.end(), comp_black);

        for (valid_move& m : mvs) {
            if (cur[m.u][m.v] == 0)continue;
            board b = cur.assume_move(m);
            float score = qs(b, alpha, beta, qdepth + 1);
            if (cur.turn == 1) {
                alpha = max(alpha, score);
                if (alpha >= beta)return beta;
            }
            else{
                beta = min(beta, score);
                if (alpha >= beta)return alpha;
            }
        }
        return (cur.turn == 1) ? alpha:beta;
    }

    int count_attacking_squares(int side){
        bool dd[9][9];
        for (int i =1;i<=8;i++){
            for(int j = 1;j<=8;j++) dd[i][j] = false;
        }
        int ret = 0;
        for (int i = 1; i<=8;i++) {
            for (int j = 1; j<=8;j++) {
                if (s[i][j]*side <= 0) continue;
                int type = abs(s[i][j]);

                if (type == 6){
                    for (int dc : {-1, 1}) {
                        if (in_bounds(i + side, j + dc) and s[i+side][j+dc]*side <= 0 and dd[i+side][j+dc]==false){
                            ret++;
                            dd[i+side][j+dc]=true;
                        }
                    }
                }
                else{
                    for (auto [dr, dc] : directional[type]) {
                        for (int r = i+dr, c=j+dc; in_bounds(r, c); r+= dr,c+= dc) {
                            if(s[r][c]*side <= 0 and dd[r][c]==false){
                                ret++;
                                dd[r][c]=true;
                            }
                            if (s[r][c] != 0 or is_slide[type] == false) break;
                        }
                    }
                }
            }
        }
        return ret;
    }

    vector<valid_move> get_all_moves(int side){
        vector<valid_move> pass;
        for (int i = 1; i<=8;i++) {
            for (int j = 1; j<=8;j++) {
                if (s[i][j]*side <= 0) continue;
                int type = abs(s[i][j]);

                if (type == 6){
                    if (test_move({i,j,i+side,j},side)==true and s[i+side][j]==0 ){
                        board n_board = assume_move({i,j,i+side,j});
                        pass.push_back({i,j,i+side,j,n_board.rating()});
                    }
                    for (int dc : {-1, 1}) {
                        if (in_bounds(i + side, j + dc)) {
                            bool normal_cap = (s[i + side][j + dc] * side < 0);
                            bool ep_cap = (i + side == ep_i and j + dc == ep_j);
                            if ((normal_cap || ep_cap) and test_move({i, j, i + side, j + dc}, side)) {
                                board n_board = assume_move({i, j, i + side, j + dc});
                                pass.push_back({i, j, i + side, j + dc, n_board.rating()});
                            }
                        }
                    }
                    if ( (side == 1 and i==2 and s[i+side][j] ==0 and s[i+side*2][j]==0) or
                        (side==-1 and i==7 and s[i+side][j] ==0 and s[i+side*2][j]==0) ){
                        if (test_move({i,j,i+side*2,j},side)==true and s[i+side*2][j]==0 ){
                            board n_board = assume_move({i,j,i+side*2,j});
                            pass.push_back({i,j,i+side*2,j,n_board.rating()});
                        }
                    }
                }

                else{
                    for (auto [dr, dc] : directional[type]) {
                        for (int r = i+dr, c=j+dc; in_bounds(r, c); r+= dr,c+= dc) {

                            if (test_move({i,j,r,c},side)==true and s[r][c]*side <= 0){
                                board n_board = assume_move({i,j,r,c});
                                pass.push_back({i,j,r,c,n_board.rating()});
                            }

                            if (s[r][c] != 0 or is_slide[type] == false) break;
                        }
                    }
                    //castling
                    int home = (side == 1) ? 1 : 8;
                    int idx = (side == 1) ? 1 : 0;
                    if (type == 1 and i == home and j == 5 and !is_check(side)) {
                        if (castle[idx][1] and s[home][6] == 0 and s[home][7] == 0 and s[home][8] == 3 * side and
                            test_move({home, 5, home, 6}, side) and test_move({home, 5, home, 7}, side)) {
                            board n_board = assume_move({home, 5, home, 7});
                            pass.push_back({home, 5, home, 7, n_board.rating()});
                        }
                        if (castle[idx][0] and s[home][4] == 0 and s[home][3] == 0 and s[home][2] == 0 and s[home][1] == 3 * side and
                            test_move({home, 5, home, 4}, side) and test_move({home, 5, home, 3}, side)) {
                            board n_board = assume_move({home, 5, home, 3});
                            pass.push_back({home, 5, home, 3, n_board.rating()});
                        }
                    }
                }
            }
        }
        return pass;
    }

    bool is_checkmate(int side){
        vector<valid_move>mvs = get_all_moves(side);
        bool check = is_check(side);
        if (mvs.size()==0 and check==true)return true;
        return false;
    }
    bool is_stale(int side){
        vector<valid_move>mvs = get_all_moves(side);
        bool check = is_check(side);
        if (mvs.size()==0 and check==false)return true;
        return false;
    }
    pair<valid_move,float> get_best_move(board& cur, int depth, int side,float alpha = -1e6f, float beta = 1e6f){
        if (depth==0) return {{-1,-1,-1,-1},qs(cur,alpha,beta)};
        float best_rating = -1e6f*cur.turn;
        vector<valid_move>mvs = cur.get_all_moves(cur.turn);
        if (mvs.empty()){
            return {{-1, -1, -1, -1}, cur.is_check(cur.turn) ? ((-999.0f-depth) * cur.turn):0.0f};
        }
        valid_move choice = mvs[0];
        if (cur.turn==1) sort(mvs.begin(),mvs.end(),comp_white);
        else sort(mvs.begin(),mvs.end(),comp_black);


        for (valid_move&m:mvs){
            board b = cur.assume_move(m);
            pair<valid_move,float> ret = cur.get_best_move(b,depth-1,cur.turn*-1,alpha,beta);
            if (cur.turn==-1){
                if (best_rating>ret.second){
                    best_rating = ret.second;
                    choice = m;
                }
                beta = min(beta, best_rating);
                if (alpha >= beta) break;
            }
            else{
                if (best_rating<ret.second){
                    best_rating = ret.second;
                    choice = m;
                }
                alpha = max(alpha, best_rating);
                if (alpha >= beta) break;
            }
        }
        return {choice,best_rating};
    }
};
#endif // CESS_ENGINE_HPP_INCLUDED
