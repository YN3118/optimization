#include <stdio.h>
#include <math.h>

int kaijou(int n)
{
  int result = 1;
  for (int i = 1; i <= n; i++)
  {
    result *= i;
  }
  return result;
}

int main()
{
  int n;
  printf("整数を入力\n");
  scanf("%d",&n);
  printf("1から%dまでの整数の積は%dです\n",n,kaijou(n));
  return 0;
}