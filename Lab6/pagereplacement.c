#include<stdio.h>
int OTP(int a[50], int frames[5], int pos, int frame, int n)
{
	int flag[5] = { 0,0,0,0,0 };
	int i = pos + 1;
	if(i == n) return 0; // N#u l$i trang xu&t hiê(n ) ngay v, tr- c.a trnag cu/i
	for (i; i < n; i++)
	{
		int t = 0;
		for (t = 0; t < frame; t++)
			if (frames[t] == a[i])
				flag[t] = 1;
		int count = 0;
		for (t = 0; t < frame; t++) // Đ#m s/ c1c trang c2 nhu c3u truy xu&t
			if (flag[t] == 1)
				count++;
		if (count == frame) // S/ trang c2 nhu c3u truy xu&t b6ng v7i s/ frames
		{
			int f = 0;
			for (f; f < frame; f++)
			if (frames[f] == a[i])
			return f;
		}
		if (i == n - 1) // Trư;ng h<p s/ trang c=n l>i c2 nhu c3u truy xu&t -t hơn s/ frames
		{
			int i = 0;
			for (i; i < frame; i++)
			if (flag[i] == 0)
			return i;
		}
	}
}
int IsExist(int a, int temp[50], int index)
{
	int i = 0;
	for (i; i < index; i++)
		if (a == temp[i])
			return 1;
	return 0;
}
int LRU(int a[50], int frames[5], int pos, int frame, int n)
{
	int temp[50]; // Lưu c1c gi1 tr, đư<c truy xu&t tB v, tr- pos tr) vC trư7c
	int j = 0;
	int i = pos - 1;
	for (i; i >= 0; i--)
	{
		if (j == 0)
		{
			temp[j] = a[i];
			j++;
		}
		else
		{
			if (IsExist(a[i], temp, j) == 0)
			{
				temp[j] = a[i];
				j++;
			}
			if (j == frame) // TGm th&y ph3n tH c2 l3n truy xu&t xanh&t
			{
				int t = 0;
				for (t; t < frame; t++)
					if (frames[t] == a[i])
						return t;
			}
		}
	}
}
int DefaultInput(int a[50])
{
	int n;
	n = 11;
	int b[11] = { 2,1,5,2,0,1,5,1,0,0,7 };
	int i = 0;
	for (i; i < n; i++)
		a[i] = b[i];
	a[i] = 0;
	return n;
}
int ManualInput(int a[50])
{
	int n;
	printf(" \nNhập số phần tử chuỗi tham chiếu: \n");
	scanf("%d", &n);
	printf(" \nNhập vào chuỗi tham chiếu: \n");
	int i = 0;
	for (i; i < n; i++)
		scanf("%d", &a[i]);
	return n;
}
int main()
{
	int i, j, n, a[50], frames[5], frame, k, available, count = 0;
	int input;
	printf("---- - Page Replacement algorithm---- -\n");
	printf("1. Default referenced sequence.\n");
	printf("2. Manual input sequence.\n");
	scanf("%d", &input);
	if (input == 1)
		n = DefaultInput(a);
	if (input == 2)
		n = ManualInput(a);
	printf("\nInput page frames: \n");
	scanf("%d", &frame);
	int y = 0;
	for (y; y < frame; y++)
		frames[y] = -1; // Ban đ3u c1c frames đCu tr/ng
	printf("------Page Replacement algorithm-----\n");
	printf("1. FIFO Algorithm\n");
	printf("2. OPT(optimal) Algorithm\n");
	printf("3. LRU Algorithm\n");
	int choose;
	scanf("%d", &choose);
	if (choose == 1)
		printf("---FIFO Page Replacement algorithm---\n");
	if (choose == 2)
		printf("------OTP Page Replacement algorithm-----\n");
	if (choose == 3)
		printf("------LRU Page Replacement algorithm-----\n");
	j = 0;
	printf("\t|Chu$i|\t|Khung trang");
	for (k = 0; k < frame - 1; k++)
		printf("\t");
	printf("|\n");
	for (i = 0; i < n; i++)
	{
		printf("\t|  %d  |\t", a[i]);
		available = 0; // Ki`m tra trang c2 san trong c1c frames hay không
		for (k = 0; k < frame; k++)
			if (frames[k] == a[i]) // N#u trang c2 san
				available = 1;
		if (available == 0) // Thay th# trang n#u không c2 san trong c1c frames
		{
			if (choose == 1)
			{
				frames[j] = a[i];
				j = (j + 1) % frame;
			}
			else if (choose == 2)
			{
				if (i < frame)
				{
					frames[j] = a[i];
					j++;
				}
				else
					frames[OTP(a, frames, i, frame, n)] = a[i];
			}
			else if (choose == 3)
			{
				if (i < frame)
				{
					frames[j] = a[i];
					j++;
				}
				else
					frames[LRU(a, frames, i, frame, n)] = a[i];
			}
			count++;
			printf("|");
			for (k = 0; k < frame; k++)
				printf("%d\t", frames[k]);
			printf("| F"); // D&u hiê(u nhâ(n bi#t khi xdy ra l$i trang
		}
		else
		{
			printf("|");
			for (k = 0; k < frame; k++)
				printf("%d\t", frames[k]);
			printf("|");
		}
		printf("\n");
	}
	printf("Số trang lỗi là: %d\n", count);
	return 0;
}
