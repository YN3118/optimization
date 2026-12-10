#include <stdio.h>
#include <math.h>

double shortcake(double r, int n)
{
  double h = r * 2 / 3;
  double pi = 3.14159;
  double v = r * r * pi * h / n;
  return v;
}
int main()
{
  double r;
  int n;
  printf("ホールケーキの半径は?");
  scanf("%lf", &r);
  printf("分配する人数は?");
  scanf("%d", &n);
  double v = shortcake(r, n);
  printf("分割したショートケーキの体積:%f\n", v);

  return 0;
}