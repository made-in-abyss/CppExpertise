#include <bits/stdc++.h>
using namespace std;
//gg
class matrix {
private:
public:
  vector<vector<double>> store;
  int row, column = 0;
  matrix() = default;
  matrix(int n, int m) : row(n), column(m), store(n, vector<double>(m, 0.0)) {}
  void fill_randomize(double std_dev = 0.1) {
      static mt19937 rng(random_device{}());
      normal_distribution<double> dist(0.0, std_dev);
      for (auto& row : store) {
          for (double& val : row) {
              val = dist(rng);
          }
      }
  }
  void fill(double x){
    for(auto&i:store){
      for (auto&j:i) j = x;
    }
  }
};


matrix mult(const matrix&a, const matrix&b){
  matrix res(a.row,b.column);
  if (a.column!=b.row) return res;
  for (int i = 0;i<a.row;i++){
    for(int j = 0;j<b.column;j++){
      for (int k = 0;k<a.column;k++) res.store[i][j] += a.store[i][k]*b.store[k][j];
    }
  }
  return res;
}

matrix sum_cols(const matrix& a) {
    matrix res(1, a.column);
    for (int i = 0; i < a.row; i++) {
        for (int j = 0; j < a.column; j++) {
            res.store[0][j] += a.store[i][j];
        }
    }
    return res;
}

matrix transpose(const matrix&a){
  matrix res(a.column,a.row);
  for(int i = 0;i<a.row;i++){
    for(int j = 0;j<a.column;j++){
      res.store[j][i] = a.store[i][j];
    }
  }
  return res;
}

double sigmoid(double z) {
    z = clamp(z,-500.0,500.0);
    return 1.0 / (1.0 + exp(-z));
}

class mlp{ ///MLP
private:
public:
  matrix w1,w2,b1,b2,x,y,a,z,sig;
  mlp(matrix&dx,matrix&dy,double learning_rate =0.001, int train_time = 200000, int neurons = 4){
    int row = dx.row;
    int features = dx.column;
    w1 = matrix(features,neurons);
    a= matrix(row,neurons);
    b1= matrix(1,neurons);
    z= matrix(row,neurons);
    w2= matrix(neurons,1);
    b2= matrix(1,1);
    sig = matrix(row,1);
    x = dx;
    y = dy;

    w1.fill_randomize();
    w2.fill_randomize();
    for(int i =0;i<train_time;i++){
      forward();
      backward(learning_rate);
    }
  }
  void forward(){
    a = mult(x,w1);
    for(auto&vec:a.store){
      for(int i = 0;i<vec.size();i++){
        vec[i]+=b1.store[0][i];
      }
    }
    for(int i = 0; i<a.row; i++){
      for(int j = 0;j<a.column;j++){
        z.store[i][j] = (a.store[i][j]>0)? a.store[i][j]:0;
      }
    }
    matrix a2 = mult(z,w2);
    for(auto&vec:a2.store){
      for(int i = 0;i<vec.size();i++){
        vec[i]+=b2.store[0][i];
      }
    }
    sig = matrix(a2.row, a2.column);
    for(int i = 0;i<a2.row;i++){
      for (int j = 0;j<a2.column;j++){
        sig.store[i][j] = sigmoid(a2.store[i][j]);
      }
    }
  }
  void backward(double learning_rate = 0.001){
    matrix da2(sig.row, sig.column);
    for (int i = 0; i<sig.row; i++) {
      for (int j = 0; j<sig.column; j++) {
          da2.store[i][j] =(sig.store[i][j]-y.store[i][j])/x.row;
      }
    }
    //a2 = z*w2
    //=>w2 = a2 * 1/z
    matrix dw2 = mult(transpose(z),da2);
    matrix db2 = sum_cols(da2);

    //a2 = z*w2
    //=>z = a2 * 1/w2
    matrix dz = mult(da2, transpose(w2));
    //a1 and relu
    matrix da(a.row,a.column);
    for(int i = 0;i<a.row;i++){
      for(int j = 0;j<a.column;j++){
        da.store[i][j] = dz.store[i][j]*(a.store[i][j]>0);
      }
    }
    matrix db1 = sum_cols(da);
    //a1 = x*w1
    //=>w1 = a1 * 1/x
    matrix dw1 = mult(transpose(x),da);
    for(auto&vec:dw2.store){
      for(auto&j:vec){
        j = (j>3.0)? 3.0:j;
        j = (j<-3.0)? -3.0:j;
      }
    }
    for(auto&vec:dw1.store){
      for(auto&j:vec){
        j = (j>3.0)? 3.0:j;
        j = (j<-3.0)? -3.0:j;
      }
    }
    for(int i = 0;i<w1.row;i++){
      for (int j = 0;j<w1.column;j++){
        w1.store[i][j] -= learning_rate*dw1.store[i][j];
      }
    }
    for(int i = 0;i<w2.row;i++){
      for (int j = 0;j<w2.column;j++){
        w2.store[i][j] -= learning_rate*dw2.store[i][j];
      }
    }
    for(int i = 0;i<b1.row;i++){
      for (int j = 0;j<b1.column;j++){
        b1.store[i][j] -= learning_rate*db1.store[i][j];
      }
    }
    for(int i = 0;i<b2.row;i++){
      for (int j = 0;j<b2.column;j++){
        b2.store[i][j] -= learning_rate*db2.store[i][j];
      }
    }
  }
};



int main() {
  matrix x_train(40, 6);
  matrix y_train(40, 1);
  mlp model(x_train, y_train, 0.01, 100000, 6);
  cout<<"trained\n";
}
