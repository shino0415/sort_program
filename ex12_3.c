/*
ソート対象のデータ列のサイズ(size)を増加させた場合の所要時間とその考察（計測時はDEBUG_FLGを0にすること）
	計測結果:
		size=100: 0.000[sec]
		size=1000: 0.000[sec]
		size=10000: 0.003[sec]
		size=100000: 0.012[sec]
		他のサイズでも計測した場合はその結果も示す
	考察:
		ピボットの値によって、ソートする必要のない箇所が生じるため、
		比較回数や交換回数が最小限に抑えられるため、
		ほかのソートアルゴリズムと比較すると短い時間ですむ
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
void quick_sort(int a[], int size);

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
	quick_sort(array, size);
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

void quick_sort(int a[], int size)
{
	/*ピボットよりも小さい値のポインタ*/
	int small = 0;
	/*ピボットよりも大きい値のポインタ*/
	int large = size - 2;
	/*ピボットよりも小さい値の個数*/
	int small_size = 0;
	/*ピボットよりも大きい値の個数*/
	int large_size = 0;
	/*値入れ替えのときに用いる変数*/
	int tmp;
	
	/*smallとlargeが重なるまで継続*/
	while(small < large){
		/*左から順にsmallを移動していき、ピボットよりも大きい値を見つけたらストップ*/
		while(a[small] < a[size - 1]) {
			/*smallを右に一個移動*/
			small++;
			/*small_sizeに+1*/
			small_size++;
		}
		/*smallとlargeが重なったらループから出る*/
		if(small == large) break;
		/*右から順にlargeを移動していき、ピボットよりも小さい値を見つけたらストップ*/
		while(a[large] >= a[size - 1]) {
			/*largeを左に一個移動*/
			large--;
			/*large_sizeに+1*/
			large_size++;
			/*smallとlargeが重なったらループから出る*/
			if(small == large) break;
		}
		/*(3行)largeとsmallが示す値を交換*/
		tmp = a[large];
		a[large] = a[small];
		a[small] = tmp;
	}
	/*large_sizeに+1*/
	large_size++;
	
	/*(3行)ピボットよりもlargeの示す値の方が大きければそれらを交換*/
	if(a[size - 1] < a[large]){
		tmp = a[size - 1];
		a[size - 1] = a[large];
		a[large] = tmp;
	}

	/*for文で使う変数*/
	int i;

	/*small_sizeが1より大きいならquick_sortする*/
	if(small_size > 1){
		quick_sort(a, small_size);
	}
	/*large_sizeが1より大きいならquick_sortする*/
	if(large_size > 1){
		/*ピボットよりも大きい部分の数値を入れるための配列の定義*/
		int la[large_size];
		/*ピボットよりも大きい部分の配列をつくる*/
		for(i = 0; i < large_size; i++){
			la[i] = a[large + i + 1];
		}
		/*quick_sortする*/
		quick_sort(la, large_size);
		/*ソート済みのピボットよりも大きい部分の配列をもとの配列に代入する*/
		for(i = 0; i < large_size; i++){
			a[large + 1 + i] = la[i];
		}
	}

	/*デバッグ用のコード*/
	#if DEBUG_FLG
		for(int idx = 0; idx < size; idx++) printf("%d,", a[idx]);
		printf("\n");
	#endif
};
