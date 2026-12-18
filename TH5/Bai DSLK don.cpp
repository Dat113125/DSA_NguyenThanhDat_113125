#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char Hten[30];
    int masv;
    float d1, d2, d3;
} SV;

typedef struct tagNode {
    SV infor;
    struct tagNode *link;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int ssv;
} LList;

void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->ssv = 0;
}

int emptyList(LList L) {
    return (L.ssv == 0);
}

void insert_Head(LList *L, SV x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = NULL;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } 
	else {
        pp->link = L->pHead;
        L->pHead = pp;
    }
    L->ssv++;
}

void insert_Tail(LList *L, SV x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = NULL;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } 
	else {
        L->pTail->link = pp;
        L->pTail = pp;
    }
    L->ssv++;
}

void insert_After(LList *L, Node *q, SV x) {
    if (NULL == q) return;
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = q->link;
    q->link = pp;
    if (q == L->pTail) L->pTail = pp;
    L->ssv++;
}

Node *timtheomaSV(LList L, int ma) {
    Node *p = L.pHead;
    while (p != NULL) {
        if (p->infor.masv == ma) return p;
        p = p->link;
    }
    return NULL;
}

void chen_tang(LList *L, SV x) {
    Node *pp = L->pHead, *q = NULL;
    while (pp != NULL && pp->infor.masv < x.masv) {
        q = pp;
        pp = pp->link;
    }
    if (pp == L->pHead) insert_Head(L, x);
    else insert_After(L, q, x);
}

void tach(LList L, LList *L1, LList *L2) {
    initList(L1);
    initList(L2);
    Node *pp = L.pHead;
    while (pp != NULL) {
        if (pp->infor.d1 >= 8 || pp->infor.d2 >= 8 || pp->infor.d3 >= 8)
            insert_Head(L1, pp->infor);
        else
            insert_Head(L2, pp->infor);
        pp = pp->link;
    }
}

void ghep(LList L1, LList L2, LList *L) {
    initList(L);
    Node *pp1 = L1.pHead;
    Node *pp2 = L2.pHead;
    while (pp1 != NULL && pp2 != NULL) {
        insert_Head(L, pp1->infor);
        insert_Head(L, pp2->infor);
        pp1 = pp1->link;
        pp2 = pp2->link;
    }
    while (pp1 != NULL) {
        insert_Head(L, pp1->infor);
        pp1 = pp1->link;
    }
    while (pp2 != NULL) {
        insert_Head(L, pp2->infor);
        pp2 = pp2->link;
    }
}

void del_Head(LList *L) {
    if (emptyList(*L)) return;
    Node *pp = L->pHead;
    L->pHead = pp->link;
    free(pp);
    L->ssv--;
    if (L->pHead == NULL) L->pTail = NULL;
}

void del_After(LList *L, Node *q) {
    if (NULL == q || NULL == q->link) return;
    Node *pp = q->link;
    q->link = pp->link;
    if (pp == L->pTail) L->pTail = q;
    free(pp);
    L->ssv--;
}

void del_K(LList *L, char K[30]) {
    Node *pp = L->pHead, *q = NULL;
    while (pp != NULL && !strstr(pp->infor.Hten, K)) {
        q = pp;
        pp = pp->link;
    }
    if (NULL == pp) return;
    if (pp == L->pHead) del_Head(L);
    else del_After(L, q);
}

void nhap(SV *x) {
    printf("Nhap ma sv: ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten sv: ");
        scanf(" %29[^\n]", x->Hten);
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}

void in(SV x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.Hten, x.masv, x.d1, x.d2, x.d3);
}

void processList(LList L) {
    Node *pp = L.pHead;
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->link;
    }
}

void freeList(LList *L) {
    while (!emptyList(*L)) {
        del_Head(L);
    }
}


void sxepchon(LList L){
	Node *vtmin;
	Node *i, *j;
	for(i = L.pHead; i->link!= NULL; i=i->link){
		vtmin = i;
		for(j = i->link; j!=NULL; j=j->link){
			if(j->infor.masv < vtmin->infor.masv)
				vtmin = j;
		}			
		if(vtmin !=i){
			SV tg = vtmin->infor;
			vtmin->infor = i->infor;
			i->infor = tg;
		}	
	}
}

int main() {
    LList L, L1, L2;
    Node *q;
    int kt = 0, maTim;
    SV x;

    initList(&L);
    initList(&L1);
    initList(&L2);

    do {
        printf("\nChuong trinh lam viec voi DSLK don SV\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac trong danh sach");
        printf("\n4: Chen tang");
        printf("\n5: Tach mot danh sach thanh nhieu danh sach");
        printf("\n6: Ghep nhieu danh sach vao thanh mot danh sach");
        printf("\n7: Xoa nut dau danh sach");
        printf("\n8: Xoa nut sau mot nut khac trong danh sach");
        printf("\n9: Xoa nut co khoa K trong danh sach");
        printf("\n10: Duyet ds");
        printf("\n11: Sap xep theo ma sinh vien tang dan");
        printf("\n0: Thoat");
        printf("\nMoi ban chon: ");

        int chon;
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("Nhap thong tin sv can them:\n");
                nhap(&x);
                if (x.masv > 0)
                    insert_Head(&L, x);
                    in(x);
                break;

            case 2:
                printf("Nhap thong tin sv can them:\n");
                nhap(&x);
                if (x.masv > 0)
                    insert_Tail(&L, x);
                    in(x);
                break;

            case 3:
                printf("Nhap ma sv nut moc q: ");
                scanf("%d", &maTim);
                q = timtheomaSV(L, maTim);
                if (q == NULL) {
                    printf("Khong tim thay sv co ma %d!\n", maTim);
                } else {
                    printf("Nhap thong tin sv can them sau ma %d:\n", maTim);
                    nhap(&x);
                    if (x.masv > 0)
                        insert_After(&L, q, x);
                        in(x);
                }
                break;

            case 4:
                printf("Nhap thong tin sv can chen tang:\n");
                nhap(&x);
                if (x.masv > 0)
                    chen_tang(&L, x);
                    in(x);
                break;

            case 5:
                tach(L, &L1, &L2);
                printf("Da tach thanh L1 (co diem >= 8) va L2:\n");
                printf("--- Danh sach L1 ---\n");
                processList(L1);
                printf("--- Danh sach L2 ---\n");
                processList(L2);
                break;

            case 6:
                ghep(L1, L2, &L);
                printf("Da ghep L1 va L2 vao danh sach L:\n");
                processList(L);
                break;

            case 7:
                if (emptyList(L)) {
                    printf("Danh sach rong!\n");
                } else {
                    del_Head(&L);
                    printf("Da xoa nut dau danh sach.\n");
                }
                break;

            case 8:
                printf("Nhap ma sv nut q (se xoa nut ngay sau q): ");
                scanf("%d", &maTim);
                q = timtheomaSV(L, maTim);
                if (q == NULL) {
                    printf("Khong tim thay sv co ma %d!\n", maTim);
                } else if (q->link == NULL) {
                    printf("Khong co nut nao dung sau sv co ma %d!\n", maTim);
                } else {
                    del_After(&L, q);
                    printf("Da xoa nut sau sv co ma %d.\n", maTim);
                }
                break;

            case 9: {
                char K[30];
                printf("Moi ban nhap ten/tu khoa sv can tim va xoa: ");
                scanf(" %29[^\n]", K);
                del_K(&L, K);
                printf("Da xu ly xoa (neu tim thay ten chua '%s').\n", K);
                break;
            }

            case 10:
                printf("Thong tin sv da luu:\n");
                processList(L);
                break;
                
            case 11:
            	sxepchon(L);
            	printf("Da sap xep thanh cong sv theo ma\n");
            	break;

            case 0:
                printf("Dang thoat chuong trinh...\n");
                freeList(&L);
                freeList(&L1);
                freeList(&L2);
                kt = 1;
                break;

            default:
                printf("Lua chon khong hop le!\n");
                break;
        }
    } while (kt == 0);

    return 0;
}
