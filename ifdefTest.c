#include <stdio.h>

#define DEBUG_FLG (1)

int main(void)
{
	int size = 5;
	int a[5] = {1, 2, 3, 4, 5};
	
	#if DEBUG_FLG
		for(int i = 0; i < size; i++) printf("%d,", a[i]);
		printf("\n");
	#endif
	
	printf("Hello World\n");
	
	return 0;
}