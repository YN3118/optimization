#include "entropy.hpp"

// コンストラクタ
Entropy::Entropy()
{
}

// エントロピー計算
double Entropy::calc_Entropy(const vector<Individual> &individuals, const Parameter &param) const
{
  // 設計変数を正規化
  vector<vector<double>> y = nomaralize(individuals, param);

  // 確率計算
  vector<vector<double>> Pjb(y.size(), vector<double>(B, 0.0));

  Pjb = calc_Pjb(y);

  // 正規化エントロピー計算
  vector<double> HjS(param.dimension, 0.0);
  HjS = calc_nomalEntropy(Pjb);

  double HS = 0.0;
  for (int i = 0; i < param.dimension; i++)
  {
    HS += HjS[i] / param.dimension;
  }

  return HS;
}

// 設計変数正規化
vector<vector<double>> Entropy::nomaralize(const vector<Individual> &individual, const Parameter &param) const
{
  // 次元数 × 個体数のvectorを生成
  vector<vector<double>> y(param.dimension, vector<double>(individual.size(), 0.0));
  for (int i = 0; i < param.dimension; i++)
  {
    for (int j = 0; j < individual.size(); j++)
    {
      y[i][j] = (individual[j].x[i] - param.min_value[i]) / (param.max_value[i] - param.min_value[i]);
    }
  }
  return y;
}

// 確率計算
vector<vector<double>> Entropy::calc_Pjb(const vector<vector<double>> &y) const
{
  // 次元数 × 分割数のvectorを生成
  vector<vector<double>> Pjb(y.size(), vector<double>(B, 0.0));
  for (int b = 0; b < B; b++)
  {
    for (int i = 0; i < y.size(); i++)
    {
      int n = 0;
      double lower = static_cast<double>(b) / B;
      double upper = static_cast<double>(b + 1) / B;
      n = count_if(y[i].begin(), y[i].end(), [this, b, lower, upper](double x)
                   { 
                    if(b == B - 1)
                    {
                      return lower <= x && x <= upper;
                    } 
                    return lower <= x && x < upper; });
      Pjb[i][b] = static_cast<double>(n) / y[i].size();
    }
  }

  return Pjb;
}

// 正規化エントロピー
vector<double> Entropy::calc_nomalEntropy(vector<vector<double>> &Pjb) const
{
  vector<double> HjS(Pjb.size(), 0.0);
  for (int i = 0; i < HjS.size(); i++)
  {
    for (int b = 0; b < B; b++)
    {
      if (Pjb[i][b] != 0)
      {
        HjS[i] += Pjb[i][b] * log(Pjb[i][b]);
      }
    }
    HjS[i] = -HjS[i] / log(B);
  }
  return HjS;
}

// ある個体を除いたときのエントロピーを計算
vector<double> Entropy::calc_Eiraw(const vector<Individual> &individuals, const Parameter &param) const
{
  vector<double> Eiraw(individuals.size(), 0.0);
  for (int i = 0; i < Eiraw.size(); i++)
  {
    vector<Individual> temp = individuals;
    temp.erase(temp.begin() + i);
    Eiraw[i] = calc_Entropy(individuals, param) - calc_Entropy(temp, param);
  }
  return Eiraw;
}

// k近傍距離で新規性を計算
vector<double> Entropy::calc_Niraw(const vector<Individual> &individuals, const Parameter &param) const
{
  // 個体数 × 個体数のvectorを生成
  vector<vector<double>> d(individuals.size(), vector<double>(individuals.size()));
  vector<vector<double>> nomal = nomaralize(individuals, param);
  for (int i = 0; i < d.size(); i++)
  {
    for (int j = 0; j < d[i].size(); j++)
    {
      if (i == j)
      {
        d[i][j] = 0.0;
      }
      else
      {
        double sum = 0.0;
        for (int k = 0; k < param.dimension; k++)
        {
          sum += pow(nomal[k][i] - nomal[k][j], 2);
        }
        d[i][j] = sum;
      }
    }
  }

  // dを個体毎にソートし，近いk個体を用いてNirawを計算
  vector<double> Niraw(d.size(), 0.0);
  for (int i = 0; i < d.size(); i++)
  {
    sort(d[i].begin(), d[i].end());

    // j = 0には0(自分自身との距離)が入っている
    for (int j = 1; j <= k; j++)
    {
      Niraw[i] += d[i][j] / k;
    }
  }
  return Niraw;
}