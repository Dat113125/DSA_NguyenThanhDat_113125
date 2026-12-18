#include<stdio.h>
#include<string.h>

typedef struct{
	char Hten[30];
	int ma;
	float d1,d2,d3;
}SV;

void nhap(SV a[], int n){
	for(int i = 0; i < n; i++){
		scanf("%d%s%f%f%f", &a[i].ma, a[i].Hten, &a[i].d1, &a[i].d2, &a[i].d3);
	}
}

void in(SV a[], int n){
	for(int i = 0; i < n; i++){
		printf("%d %s %.2f %.2f %.2f %.2f\n", a[i].ma, a[i].Hten, a[i].d1, a[i].d2, a[i].d3, (a[i].d1+a[i].d2+a[i].d3)/3);
	}
}

void doicho(SV &a, SV &b){
	SV temp = a;
	a = b;
	b = temp;
}

void sxepchon(SV a[], int n){
	int vtmin;
	for(int i = 0; i<n-1; i++){
		vtmin = i;
		for(int j = i+1; j<n; j++){
			if(strcmp(a[j].Hten, a[vtmin].Hten) < 0 || strcmp(a[j].Hten, a[vtmin].Hten) == 0 && a[j].ma < a[vtmin].ma)
				vtmin = j;
		}			
		if(vtmin !=i)
			doicho(a[vtmin], a[i]);
	}
}

int main(){
	SV a[100];
	int n;
	scanf("%d", &n);
	nhap(a, n);
	printf("Ban dau\n");
	in(a, n);
	sxepchon(a, n);
	printf("Da sap xep\n");
	in(a, n);
}
