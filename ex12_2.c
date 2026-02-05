/*
ソート対象のデータ列のサイズ(size)を増加させた場合の所要時間とその考察（計測時はDEBUG_FLGを0にすること）
	計測結果:
		size=100: 0.000[sec]
		size=1000: 0.000[sec]
		size=10000: 0.003[sec]
		size=100000: 0.016[sec]
		size=200000: 0.033[sec]
		size=1000000: 0.165[sec]
		他のサイズでも計測した場合はその結果も示す
	考察: すべて交換した場合、sizeがn倍されると、所要時間が約n倍になる。
		　マージソートは、要素を最小単位まで分ける。
		　そのため、ソートのために必要な作業が要素数に比例すると思われる。
	*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifndef DEBUG_FLG /*この行は変更しないでください*/
#define DEBUG_FLG (0) /*ローカルでのテスト時は1, 提出時は0にする*/
#endif /*この行は変更しないでください*/

#define SEED_NUM 100

int* gen_rnd_num_seq(int size, int swap_count, int seed);
int sort_check(int a[], int size);
void merge_sort(int a[], int size);

int main(void)
{
	int size, swap_count;
	int *array;
	clock_t start, end;
	
	printf("Input size: \n");
	scanf("%d", &size); /*ソート対象のデータサイズを指定*/
	printf("Input swap size: \n");
	scanf("%d", &swap_count); /*ランダムに入れ替える回数を指定*/
	if(swap_count > size) exit(1);
	
	array = gen_rnd_num_seq(size, swap_count, SEED_NUM); /*ランダム列生成*/
	if(array == NULL) return 0;
	
	start = clock();
	merge_sort(array, size);
	end = clock();
	printf("%10.3f [sec]\n", (double)(end - start) / CLOCKS_PER_SEC);
	
	if (sort_check(array, size) != 0) printf(" ソートできていません \n");
	
	free(array);
	return 0;
}

int* gen_rnd_num_seq(int size, int swap_count, int seed)
{
	int i, tmp, idx, *a;
	
	if(size < 1) return NULL;
	
	a = (int*)malloc(sizeof(int) * size);
	
	for(i = 0; i < size; i++) a[i] = i+1;
	
	if(size == 1) return a;
	
	srand(seed);
	
	for(i = 0; i < swap_count; i++) {
		idx = rand() % size;
		tmp = a[i];
		a[i] = a[idx];
		a[idx] = tmp;
	}
	
	return a;
}

/* 昇順にソートされているかをチェックする */
int sort_check(int a[], int size)
{
	int i;
	for (i = 0; i < size; i++)
		if (a[i] != i+1) return i;
	return 0;
}

void merge_sort(int a[], int size)
{
	/*x(後半の配列bのサイズ)を定義*/
	int x = size - size / 2;
	/*配列b(後半を抜き出した配列)を定義*/
	int b[x];
	/*int型の変数i,jを定義*/
	int i, j;
	/*aの後半部分をbにコピー*/
	for(j = 0; j < x; j++) b[j] = a[j + size / 2];
	/*前半の要素が2以上のときのみ、前半をさらにマージソート*/
	if((size / 2) > 1){
		merge_sort(a, size / 2);
	}
	/*後半の要素が2以上のときのみ、後半をさらにマージソート*/
	if(x > 1){
		merge_sort(b, x);
	}
	/*配列c(ソート後の配列を一旦保存するための配列)を定義*/
	int c[size];
	/*int型の変数kを定義し、0を代入*/
	int k = 0;
	/*iに0を代入*/
	i = 0;
	/*jに0を代入*/
	j = 0;
	while(k < size){
		/*前半と後半それぞれの未代入の先頭を比べて、値が小さいほうをcに追加する。
		一方を使い果たしたら、使い果たしていない方を代入していく。*/
		if((i < (size / 2) && a[i] <= b[j]) || j == x){
			/*cに前半の要素を先頭から順に追加*/
			c[k] = a[i];
			/*iに1を足す*/
			i++;
			/*kに1を足す*/
			k++;
		}
		else if((j < x && a[i] > b[j]) || i == (size / 2)){
			/*cに後半の要素を先頭から順に追加*/
			c[k] = b[j];
			/*jに1を足す*/
			j++;
			/*kに1を足す*/
			k++;
		}
	}
	/*aにcを代入*/
	for(i = 0; i < size; i++){
		a[i] = c[i];
	}

	/*デバッグ用のコード*/
	#if DEBUG_FLG
		for(int idx = 0; idx < size; idx++) printf("%d,", a[idx]);
		printf("\n");
	#endif
}