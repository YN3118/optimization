#ifndef _NSGA2_HPP_
#define _NSGA2_HPP_

#include <vector>

#include "population.hpp"
#include "individual.hpp"
#include "entropy.hpp"

class NSGA2
{
public:
  NSGA2() = default;

  // 支配されているかを判定
  bool dominates(const Individual &a, const Individual &b) const;
  // 非優越ソート
  vector<vector<int>> fastNonDominatedSort(Population &population) const;
  // 混雑距離計算
  void assignCrowdingDistance(Population &population, const vector<int> &front, const Parameter &param) const;
  // 珍しさを計算
  void assignRare(Population &population, const vector<int> &front, const Parameter &param) const;
  // スコア計算
  void assignScore(Population &population, const vector<int> &front, const Parameter &param, const int gen) const;
  // 次世代に残す個体を選択し，集団として保存
  Population environmentalSelection(Population &combined, int next_population_size, const Parameter &param, const int gen) const;
  // 優越判定
  bool isBetter(const Individual &a, const Individual &b) const;
};

// minmax正規化
vector<double> minmax_Nomalize(vector<double> &a);
#endif