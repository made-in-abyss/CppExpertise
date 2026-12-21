#include <bits/stdc++.h>
using namespace std;

/// i know this is supposed to be .hpp but who cares
class matrix {
private:
public:
  vector<vector<double>> store;
  vector<double> &operator[](int i) { return store[i]; }
  const vector<double> &operator[](int i) const { return store[i]; }
  int row, column = 0;
  matrix() = default;
  matrix(int n, int m) : row(n), column(m), store(n, vector<double>(m, 0.0)) {}
  void fill_randomize(double std_dev = 0.1) {
    static mt19937 rng(random_device{}());
    normal_distribution<double> dist(0.0, std_dev);
    for (auto &row : store) {
      for (double &val : row) {
        val = dist(rng);
      }
    }
  }
  void fill(double x) {
    for (auto &i : store) {
      for (auto &j : i)
        j = x;
    }
  }
  void clip(double low, double high) {
    for (auto &i : store) {
      for (auto &j : i)
        j = min(max(low, j), high);
    }
  }
};

double sigmoid(double z) {
  z = clamp(z, -500.0, 500.0);
  return 1.0 / (1.0 + exp(-z));
}

matrix mult(const matrix &a, const matrix &b) {
  matrix res(a.row, b.column);
  if (a.column != b.row)
    return res;
  for (int i = 0; i < a.row; i++) {
    for (int j = 0; j < b.column; j++) {
      for (int k = 0; k < a.column; k++)
        res.store[i][j] += a.store[i][k] * b.store[k][j];
    }
  }
  return res;
}

matrix sum_cols(const matrix &a) {
  matrix res(1, a.column);
  for (int i = 0; i < a.row; i++) {
    for (int j = 0; j < a.column; j++) {
      res.store[0][j] += a.store[i][j];
    }
  }
  return res;
}

matrix reLU(const matrix &a) {
  matrix res(a.row, a.column);
  for (int i = 0; i < a.row; i++) {
    for (int j = 0; j < a.column; j++) {
      res[i][j] = (a[i][j] > 0) ? a[i][j] : 0;
    }
  }
  return res;
}

matrix sigmoidification(const matrix &a) {
  matrix res(a.row, a.column);
  for (int i = 0; i < a.row; i++) {
    for (int j = 0; j < a.column; j++) {
      res[i][j] = sigmoid(a[i][j]);
    }
  }
  return res;
}

matrix transpose(const matrix &a) {
  matrix res(a.column, a.row);
  for (int i = 0; i < a.row; i++) {
    for (int j = 0; j < a.column; j++) {
      res.store[j][i] = a.store[i][j];
    }
  }
  return res;
}

class deep_learning { /// DEEP-LEARNING
private:
public:
  matrix x, y;
  vector<array<matrix, 2>> layer;
  vector<matrix> a, z;
  deep_learning(matrix &dx, matrix &dy, double learning_rate = 0.001,
                int train_time = 10000, int upper_neurons = 36,
                int lower_neurons = 6, int incremental = 2) {
    int row = dx.row;
    int features = dx.column;
    matrix wInput(features, upper_neurons + incremental);
    wInput.fill_randomize(sqrt(2.0 / features));
    matrix bInput(1, upper_neurons + incremental);
    layer.push_back({wInput, bInput});

    int ln = upper_neurons + incremental;
    for (int neurons = upper_neurons; neurons >= lower_neurons;
         neurons -= incremental) {
      matrix w(ln, neurons);
      w.fill_randomize(sqrt(2.0 / ln));
      matrix b(1, neurons);
      layer.push_back({w, b});
      ln = neurons;
    }

    matrix wOut(ln, 1);
    wOut.fill_randomize(sqrt(2.0 / ln));
    matrix bOut(1, 1);
    layer.push_back({wOut, bOut});
    x = dx;
    y = dy;

    for (int i = 0; i < train_time; i++) {
      forward();
      backward(learning_rate);
    }
  }
  void forward() {
    a.clear();
    z.clear();
    z.push_back(x);
    for (int layer_idx = 0; layer_idx < layer.size() - 1; layer_idx++) {
      matrix &wLayer = layer[layer_idx][0];
      matrix &bLayer = layer[layer_idx][1];
      matrix a1 = mult((*z.rbegin()), wLayer);
      for (auto &vec : a1.store) {
        for (int i = 0; i < vec.size(); i++) {
          vec[i] += bLayer[0][i];
        }
      }
      matrix z1 = reLU(a1);
      a.push_back(a1);
      z.push_back(z1);
    }
    matrix &wLayer = (*layer.rbegin())[0];
    matrix &bLayer = (*layer.rbegin())[1];
    matrix a1 = mult((*z.rbegin()), wLayer);
    for (auto &vec : a1.store) {
      for (int i = 0; i < vec.size(); i++) {
        vec[i] += bLayer[0][i];
      }
    }
    matrix z1 = sigmoidification(a1);
    a.push_back(a1);
    z.push_back(z1);
  }
  void backward(double learning_rate = 0.001) {
    matrix dLast((*z.rbegin()).row, (*z.rbegin()).column);
    for (int i = 0; i < dLast.row; i++) {
      for (int j = 0; j < dLast.column; j++) {
        dLast[i][j] = ((*z.rbegin())[i][j] - y[i][j]) / x.row;
      }
    }
    for (int layer_idx = layer.size() - 1; layer_idx >= 0; layer_idx--) {
      matrix dw2 = mult(transpose(z[layer_idx]), dLast);
      matrix db2 = sum_cols(dLast);
      dw2.clip(-3.0, 3.0);

      if (layer_idx > 0) {
        matrix dz1 = mult(dLast, transpose(layer[layer_idx][0]));
        matrix da2(a[layer_idx - 1].row, a[layer_idx - 1].column);
        for (int i = 0; i < a[layer_idx - 1].row; i++) {
          for (int j = 0; j < a[layer_idx - 1].column; j++) {
            da2[i][j] = dz1.store[i][j] * (a[layer_idx - 1][i][j] > 0);
          }
        }
        dLast = da2;
      }
      for (int i = 0; i < layer[layer_idx][0].row; i++) {
        for (int j = 0; j < layer[layer_idx][0].column; j++) {
          layer[layer_idx][0][i][j] -= learning_rate * dw2[i][j];
        }
      }
      for (int i = 0; i < layer[layer_idx][1].row; i++) {
        for (int j = 0; j < layer[layer_idx][1].column; j++) {
          layer[layer_idx][1][i][j] -= learning_rate * db2[i][j];
        }
      }
    }
  }
  matrix predict(const matrix &dx) {
    x = dx;
    forward();
    return (*z.rbegin());
  }
};
int main() {}
