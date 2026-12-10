#ifndef _ENTROPY_HPP_
#define _ENTROPY_HPP_
#include <vector>

#include "population.hpp"
#include "individual.hpp"
#include "parameter.hpp"
#include "random.hpp"
#include "evaluator.hpp"
#include "nsga2.hpp"
/*
各世代毎のエントロピーを計算する
母集団を受け取り，エントロピーを返す
*/
class Entropy
{
private:
  int B = 10; // 分割数
  int k = 5;  // k近傍

public:
  Entropy();
  // コンストラクタ
  explicit Entropy();
  // エントロピー計算
  double calc_Entropy(const vector<Individual> &individuals, const Parameter &param) const;
  // 設計変数正規化
  vector<vector<double>> nomaralize(const vector<Individual> &individual, const Parameter &param) const;
  // 変数がある区間に入る確率を計算
  vector<vector<double>> calc_Pjb(const vector<vector<double>> &y) const;
  // 正規化エントロピー計算
  vector<double> calc_nomalEntropy(vector<vector<double>> &Pjb) const;
  // ある個体を除いたときのエントロピーを計算
  vector<double> calc_Eiraw(const vector<Individual> &individuals, const Parameter &param) const;

  // k近傍距離を用いて，個体の新規性を計算
  // エントロピーだけでは変数の組み合わせを考慮することができない
  vector<double> calc_Niraw(const vector<Individual> &individuals, const Parameter &param) const;
};

#endif