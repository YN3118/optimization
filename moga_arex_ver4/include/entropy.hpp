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
  vector<Individual> individuals_;
public:
  // コンストラクタ
  explicit Entropy(const Population &population, const Parameter &param);
  // エントロピー計算
  void calculate();
};

#endif