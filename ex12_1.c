/*
ソート対象のデータ列のサイズ(size)を増加させた場合の所要時間とその考察（計測時はDEBUG_FLGを0にすること）
	計測結果:
		size=100: 0.000[sec]
		size=1000: 0.001[sec]
		size=10000: 0.081[sec]
		size=100000: 7.181[sec]
		他のサイズでも計測した場合はその結果も示す
	数列がほぼソートされている場合と全てランダムである場合の計測結果:
		size=10,000, swap_count=0: 3.542[sec]
		size=10,000, swap_count=10,000: 7.181[sec]
	考察: sizeがn倍になると、所領時間が約n^2倍になる。
		　最大の入れ替え回数は、size^2/2となるためであると考えられる。
	　　　また、swap_countが0だとswap_countがmaxの時の半分の所要時間となる。
		　ソートされているデータの場合、入れ替えがなく、比較の時間のみがかかるためであると考える。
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
void insertion_sort(int a[], int size);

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
	insertion_sort(array, size);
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

void insertion_sort(int a[], int size)
{
	/*int型の変数pとiを定義*/
	int p,i;
	/*int型の変数tmp1とtmp2を定義*/
	int tmp1, tmp2;
	/*a[i]を適切な位置に挿入する*/
	for(i = 1; i < size; i++){
		/*pに0を代入*/
		p = 0;
		/*a[i]の値を入れる位置よりも前の位置の時はスルー*/
		while(a[p] <= a[i] && p < i){
			p++;
		}
		/*a[i]の値を入れる場所がa[i]でない場合のみ代入処理を行う*/
		if(p <= i){
			/*tmp1にa[i]を代入*/
			tmp1 = a[i];
			/*a[i]の位置まで昇順になるようにする*/
			while(p <= i){
				/*tmp2にa[p]の値を代入*/
				tmp2 = a[p];
				/*a[p]にtmp2の値を代入*/
				a[p] = tmp1;
				/*tmp1にtmp2を代入*/
				tmp1 = tmp2;
				/*pに1を足す*/
				p++;
			}	
		}
		/*デバッグ用のコード*/
		#if DEBUG_FLG
			for(int idx = 0; idx < size; idx++) printf("%d,", a[idx]);
			printf("\n");
		#endif
	}
}