#include <cstdio>
#include <cmath>
#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

vector<double> Rotate(vector<double> a, double deg)
{
  if (a.size() != 2)
  {
    throw invalid_argument("size of vector is not 2\n");
  }

  double theta = deg / 180 * M_PI;
  vector<double> result(2, 0.0);

  result[0] = (cos(theta) * a[0]) - (sin(theta) * a[1]);
  result[1] = (sin(theta) * a[0]) + (cos(theta) * a[1]);

  return result;
}

int main()
{
  vector<double> p(2, 0.0);
  vector<double> result(2, 0.0);
  double deg = 0.0;

  cout << "please enter the x-coordinate of p" << endl;
  cin >> p[0];
  cout << "please enter the y-coordinate of p" << endl;
  cin >> p[1];
  cout << "please enter the rotation angle" << endl;
  cin >> deg;

  result = Rotate(p, deg);

  printf("(x[1], y[1]) = (%f, %f)\n", result[0], result[1]);
  return 0;
}