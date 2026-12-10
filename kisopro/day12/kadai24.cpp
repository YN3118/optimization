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

  if (0 < v && v <= 150)
  {
    printf("少ない\n");
  }
  else if (150 < v && v <= 300)
  {
    printf("ちょうどいい\n");
  }
  else if (300 < v)
  {
    printf("多い\n");
  }
  else
  {
    printf("知らん\n");
  }
  return 0;
}