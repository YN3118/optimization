#include <stdio.h>
#include <math.h>

double power(double x, int n)
{
  double a = 1;
  int i;
  for (i = 0; i < n; i++)
  {
    a = a * x;
  }
  return a;
}

int main()
{
  double x;
  int n;
  printf("正の実数を入力\n");
  scanf("%lf", &x);
  printf("べき乗を入力\n");
  scanf("%d", &n);
  printf("%.2fの%d乗は%fです\n", x, n, power(x, n));
  return 0;
}