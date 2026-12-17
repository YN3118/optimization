#include "nsga2.hpp"

bool NSGA2::dominates(const Individual &a, const Individual &b) const
{
  // 制約違反量を考慮する場合
  if (a.constraint_violation < b.constraint_violation)
  {
    return true;
  }
  if (a.constraint_violation > b.constraint_violation)
  {
    return false;
  }
  bool strictly_better = false;
  // 目的関数の数だけ調べる
  for (int m = 0; m < a.objectiveCount(); m++)
  {
    if (a.f[m] > b.f[m])
    {
      return false;
    }

    if (a.f[m] < b.f[m])
    {
      strictly_better = true;
    }
  }
  return strictly_better;
}

vector<vector<int>> NSGA2::fastNonDominatedSort(Population &population) const
{
  const int N = population.size();
  vector<vector<int>> dominated_set(N);
  vector<int> domination_count(N, 0);
  vector<vector<int>> fronts;
  vector<int> first_front;
  for (int p = 0; p < N; p++)
  {
    population[p].rank = -1;

    for (int q = 0; q < N; ++q)
    {
      if (p == q)
      {
        continue;
      }

      if (dominates(population[p], population[q]))
      {
        dominated_set[p].push_back(q);
      }
      else if (dominates(population[q], population[p]))
      {
        domination_count[p]++;
      }
    }

    if (domination_count[p] == 0)
    {
      population[p].rank = 0;
      first_front.push_back(p);
    }
  }
  fronts.push_back(first_front);
  int rank = 0;
  while (!fronts[rank].empty())
  {
    vector<int> next_front;
    for (int p : fronts[rank])
    {
      for (int q : dominated_set[p])
      {
        domination_count[q]--;

        if (domination_count[q] == 0)
        {
          population[q].rank = rank + 1;
          next_front.push_back(q);
        }
      }
    }
    rank++;
    if (!next_front.empty())
    {
      fronts.push_back(next_front);
    }
    else
    {
      break;
    }
  }
  return fronts;
}

void NSGA2::assignCrowdingDistance(Population &population, const vector<int> &front, const Parameter &param) const
{
  const int front_size = static_cast<int>(front.size());
  if (front_size == 0)
  {
    return;
  }
  if (front_size <= 2)
  {
    for (int index : front)
    {
      population[index].crowding_distance =
          numeric_limits<double>::infinity();
    }
    return;
  }
  for (int index : front)
  {
    population[index].crowding_distance = 0.0;
  }
  const int objective_count = population[front[0]].objectiveCount();
  for (int m = 0; m < objective_count; m++)
  {
    vector<int> sorted_front = front;
    sort(sorted_front.begin(), sorted_front.end(), [&](int a, int b)
         { return population[a].f[m] < population[b].f[m]; });

    const double f_min = population[sorted_front.front()].f[m];
    const double f_max = population[sorted_front.back()].f[m];

    // 端の個体の距離は無限大に設定
    population[sorted_front.front()].crowding_distance = numeric_limits<double>::infinity();
    population[sorted_front.back()].crowding_distance = numeric_limits<double>::infinity();

    if (f_max == f_min)
    {
      continue;
    }

    for (int i = 1; i < front_size - 1; i++)
    {
      const int current = sorted_front[i];
      const int previous = sorted_front[i - 1];
      const int next = sorted_front[i + 1];

      population[current].crowding_distance +=
          (population[next].f[m] - population[previous].f[m]) / (f_max - f_min);
    }
  }
}

// 珍しさを計算
void NSGA2::assignRare(Population &population, const vector<int> &front, const Parameter &param) const
{
  const int front_size = static_cast<int>(front.size());
  if (front_size == 0)
  {
    return;
  }

  Entropy entropy;
  vector<Individual> individuals;
  for (int index : front)
  {
    individuals.push_back(population.at(index));
  }
  vector<double> Eiraw(individuals.size(), 0.0);
  vector<double> Niraw(individuals.size(), 0.0);

  Eiraw = entropy.calc_Eiraw(individuals, param);
  Niraw = entropy.calc_Niraw(individuals, param);

  // EirawとNirawをmin_max正規化して，スケールをそろえる
  Eiraw = minmax_Nomalize(Eiraw);
  Niraw = minmax_Nomalize(Niraw);

  // EirawとNirawに重みをつけてrareに代入
  int i = 0;
  for (int index : front)
  {
    population.at(index).rare = (Eiraw[i] * param.weight) + (Niraw[i] * (1.0 - param.weight));
    i++;
  }
}

bool NSGA2::isBetter(const Individual &a, const Individual &b) const
{
  if (a.rank != b.rank)
  {
    return a.rank < b.rank;
  }

  return a.crowding_distance > b.crowding_distance;
}

Population NSGA2::environmentalSelection(Population &combined, int next_population_size, const Parameter &param, const int gen) const
{
  if (next_population_size <= 0)
  {
    throw invalid_argument(
        "NSGA2::environmentalSelection: next_population_size must be positive.");
  }
  vector<vector<int>> fronts = fastNonDominatedSort(combined);
  Population next_population;
  next_population.reserve(next_population_size);

  for (const auto &front : fronts)
  {
    // ランクが高いものはそのまま残す
    if (next_population.size() + static_cast<int>(front.size()) <= next_population_size)
    {
      assignCrowdingDistance(combined, front, param);
      // assignRare(combined, front, param);

      for (int index : front)
      {
        next_population.push_Back(combined[index]);
      }
    }

    // ランク内で珍しいものを残すようにする
    else
    {
      assignCrowdingDistance(combined, front, param);
      assignRare(combined, front, param);
      assignScore(combined, front, param, gen);

      vector<int> sorted_front = front;
      sort(sorted_front.begin(), sorted_front.end(), [&](int a, int b)
           { return combined[a].score > combined[b].score; });

      const int remaining = next_population_size - next_population.size();

      for (int i = 0; i < remaining; i++)
      {
        next_population.push_Back(combined[sorted_front[i]]);
      }

      break;
    }
  }

  return next_population;
}

void NSGA2::assignScore(Population &population, const vector<int> &front, const Parameter &param, const int gen) const
{
  vector<double> cd;
  vector<double> rare;

  for (int index : front)
  {
    cd.push_back(population.at(index).crowding_distance);
    rare.push_back(population.at(index).rare);
  }

  minmax_Nomalize(cd);
  minmax_Nomalize(rare);

  // スコアの重みを計算(世代が進むにつれて混雑距離の重みが大きくなる)
  double progress = min(1.0, static_cast<double>(gen) / 3000);
  double weight = 0.1 + (0.7 * progress);

  int i = 0;
  for (int index : front)
  {
    population.at(index).score = (1.0 - weight) * cd[i] + (weight) * rare[i];
    i++;
  }
}

// minmax正規化
vector<double> minmax_Nomalize(vector<double> &a)
{
  double min = *min_element(a.begin(), a.end());
  double max = *max_element(a.begin(), a.end());
  double epsiron = 1.0e-9; // 0除算を防ぐための小さな値

  // maxが無限大のときは2番目に大きな値を使う
  if (max == INFINITY)
  {
    vector<double> temp = a;
    sort(temp.begin(), temp.end());
    double first = numeric_limits<double>::min();
    double second = first;
    for (double value : temp)
    {
      if (value > first)
      {
        second = first;
        first = value;
      }
    }
    max = second;
  }

  for (int i = 0; i < a.size(); i++)
  {
    a[i] = (a[i] - min) / (max - min + epsiron);
  }
  return a;
}