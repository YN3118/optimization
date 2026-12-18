#include <stdio.h>
#include <math.h>

int main()
{
  int i, n;
  int sum = 0;
  printf("正の整数を入力してください");
  scanf("%d", &n);
  for (i = 1; i <= n; i++)
  {
    sum += i;
  }
  printf("1から%dまでの整数の和は%dです\n", n, sum);
}