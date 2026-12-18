#include<stdio.h>

void nhap(int a[], int n){
	for(int i = 0; i < n; i++){
		scanf("%d", &a[i]);
	}
}

void in(int a[], int n){
	for(int i = 0; i < n; i++){
		printf("%d ", a[i]);
	}
	printf("\n");
}

void doicho(int &a, int &b){
	int temp = a;
	a = b;
	b = temp;
}

void sxepchon(int a[], int n){
	int vtmin;
	for(int i = 0; i<n-1; i++){
		vtmin = i;
		for(int j = i+1; j<n; j++)
			if(a[j] < a[vtmin])
				vtmin = j;
			if(vtmin !=i)
				doicho(a[vtmin], a[i]);
	}
}

int main(){
	int a[100];
	int n;
	scanf("%d", &n);
	nhap(a, n);
	printf("Mang vua nhap vao la: %d\n", n);
	in(a, n);
	sxepchon(a, n);
	printf("Mang vua sap xep la: %d\n", n);
	in(a, n);
}
