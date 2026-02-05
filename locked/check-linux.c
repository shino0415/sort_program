#include <stdio.h>
#include <stdlib.h>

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

int main(void)
{
    // gen_rnd_num_seq関数の出力が想定配列と一致するか確認する
    // 想定配列：1,2,10,5,7,6,4,8,9,3
    int size = 10;
    int swap_count = 5;
    int seed = 100;
    int array_expected[10] = {1,2,10,5,7,6,4,8,9,3};

    // printf("Expected array:\n");
    // for (int i = 0; i < 10; i++) {
    //     printf("%3d ", array_expected[i]);
    // }
    // printf("\n");
    
    int *array = gen_rnd_num_seq(size, swap_count, seed);
    
    // printf("Generated array:\n");
    // for (int i = 0; i < 10; i++) {
    //     printf("%3d ", array[i]);
    // }
    // printf("\n");

    for (int i = 0; i < 10; i++) {
        if (array[i] != array_expected[i]) {
            return 1;
        }
    }

    return 0;
}

    
    