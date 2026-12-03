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
  double deg = 0.0;

  cout << "please enter the x-coordinate of p" << endl;
  cin >> p[0];
  cout << "please enter the y-coordinate of p" << endl;
  cin >> p[1];
  cout << "please enter the rotation angle" << endl;
  cin >> deg;

  if(deg < 10)
  {
    throw invalid_argument("rotation angle is too small (need 10 and over)");
  }

  int count = 0;
  while (deg * count < 360.0)
  {
    printf("(x[%d], y[%d]) = (%f, %f), rotation angle: %f °\n", count, count, p[0], p[1], deg * count);
    p = Rotate(p, deg);
    count++;
  }

  return 0;
}