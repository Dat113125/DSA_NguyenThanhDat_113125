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
    if (pp == NULL) {
        printf("Khong du bo nho!\n");
        return;
    }
    pp->infor = x;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    } else {
        pp->link = L->pHead;
        L->pHead = pp;
        L->pTail->link = L->pHead;
    }
    L->ssv++;
}

void insert_Tail(LList *L, SV x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    if (pp == NULL) {
        printf("Khong du bo nho!\n");
        return;
    }
    pp->infor = x;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    } else {
        pp->link = L->pHead;
        L->pTail->link = pp; // Sua: noi nut cuoi cu vao nut moi
        L->pTail = pp;
    }
    L->ssv++;
}

void insert_After(LList *L, Node *q, SV x) {
    if (NULL == q) return;
    Node *pp = (Node *)malloc(sizeof(Node));
    if (pp == NULL) {
        printf("Khong du bo nho!\n");
        return;
    }
    pp->infor = x;
    pp->link = q->link;
    q->link = pp;
    if (q == L->pTail) {
        L->pTail = pp;
    }
    L->ssv++;
}

Node *timtheomaSV(LList L, int ma) {
    if (emptyList(L)) return NULL; // Sua: tranh crash khi rong
    Node *pp = L.pHead;
    do {
        if (pp->infor.masv == ma) return pp;
        pp = pp->link;
    } while (pp != L.pHead);
    return NULL;
}

void chen_tang(LList *L, SV x) {
    // Sua: xu ly danh sach rong hoac chen vao dau
    if (emptyList(*L) || x.masv <= L->pHead->infor.masv) {
        insert_Head(L, x);
        return;
    }
    Node *q = L->pHead;
    Node *pp = L->pHead->link;
    while (pp != L->pHead && pp->infor.masv < x.masv) {
        q = pp;
        pp = pp->link;
    }
    insert_After(L, q, x);
}

void del_Head(LList *L) {
    if (emptyList(*L)) return;
    Node *pp = L->pHead;
    if (L->ssv == 1) { // Sua: xu ly rieng khi chi co 1 nut
        L->pHead = NULL;
        L->pTail = NULL;
    } else {
        L->pHead = pp->link;
        L->pTail->link = L->pHead;
    }
    free(pp);
    L->ssv--;
}

void del_After(LList *L, Node *q) {
    if (emptyList(*L) || q == NULL) return;
    if (L->ssv == 1 || q->link == L->pHead) { // Sua: neu nut sau q la pHead
        del_Head(L);
        return;
    }
    Node *pp = q->link;
    q->link = pp->link;
    if (pp == L->pTail) L->pTail = q;
    free(pp);
    L->ssv--;
}

int del_K(LList *L, char K[30]) {
    if (emptyList(*L)) return 0;
    Node *pp = L->pHead;
    Node *q = L->pTail;
    do {
        if (strstr(pp->infor.Hten, K) != NULL) {
            if (pp == L->pHead) del_Head(L);
            else del_After(L, q);
            return 1;
        }
        q = pp;
        pp = pp->link;
    } while (pp != L->pHead);
    return 0;
}

void freeList(LList *L) {
    while (!emptyList(*L)) {
        del_Head(L);
    }
}

void tach(LList L, LList *L1, LList *L2) {
    freeList(L1);
    freeList(L2);
    if (emptyList(L)) return; // Sua: tranh crash khi L rong
    Node *pp = L.pHead;
    do {
        if (pp->infor.d1 >= 8 || pp->infor.d2 >= 8 || pp->infor.d3 >= 8)
            insert_Tail(L1, pp->infor);
        else
            insert_Tail(L2, pp->infor);
        pp = pp->link;
    } while (pp != L.pHead);
}

void ghep(LList L1, LList L2, LList *L) {
    freeList(L);
    Node *pp1 = L1.pHead;
    Node *pp2 = L2.pHead;
    int done1 = emptyList(L1);
    int done2 = emptyList(L2);

    // Sua: ghep xen ke an toan, khong bi lap va khong crash khi 1 trong 2 DS rong
    while (!done1 || !done2) {
        if (!done1) {
            insert_Tail(L, pp1->infor);
            pp1 = pp1->link;
            if (pp1 == L1.pHead) done1 = 1;
        }
        if (!done2) {
            insert_Tail(L, pp2->infor);
            pp2 = pp2->link;
            if (pp2 == L2.pHead) done2 = 1;
        }
    }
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

void processListhead(LList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    do {
        printf("Ma SV: %d - Ho ten: %s\n", pp->infor.masv, pp->infor.Hten);
        pp = pp->link;
    } while (pp != L.pHead);
}

void inNguoc(Node *p, Node *pHead) {
    if (p->link != pHead) {
        inNguoc(p->link, pHead);
    }
    printf("Ma SV: %d - Ho ten: %s\n", p->infor.masv, p->infor.Hten);
}

void processListtail(LList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    inNguoc(L.pHead, L.pHead);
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
        printf("\nChuong trinh lam viec voi DSLK vong don SV\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac trong danh sach");
        printf("\n4: Chen tang");
        printf("\n5: Tach mot danh sach thanh nhieu danh sach");
        printf("\n6: Ghep nhieu danh sach vao thanh mot danh sach");
        printf("\n7: Xoa nut dau danh sach");
        printf("\n8: Xoa nut sau mot nut khac trong danh sach");
        printf("\n9: Xoa nut co khoa K trong danh sach");
        printf("\n10: Duyet ds tu dau");
        printf("\n11: Duyet ds tu cuoi");
        printf("\n0: Thoat");
        printf("\nMoi ban chon: ");

        int chon;
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("Nhap thong tin sv can them:\n");
                nhap(&x);
                if (x.masv > 0) {
                    insert_Head(&L, x);
                    in(x);
                }
                break;

            case 2:
                printf("Nhap thong tin sv can them:\n");
                nhap(&x);
                if (x.masv > 0) {
                    insert_Tail(&L, x);
                    in(x);
                }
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
                    if (x.masv > 0) {
                        insert_After(&L, q, x);
                    }
                }
                break;

            case 4:
                printf("Nhap thong tin sv can chen tang:\n");
                nhap(&x);
                if (x.masv > 0) {
                    chen_tang(&L, x);
                    in(x);
                }
                break;

            case 5:
                tach(L, &L1, &L2);
                printf("Da tach thanh L1 (co diem >= 8) va L2:\n");
                printf("--- Danh sach L1 ---\n");
                processListhead(L1);
                printf("--- Danh sach L2 ---\n");
                processListhead(L2);
                break;

            case 6:
                ghep(L1, L2, &L);
                printf("Da ghep L1 va L2 vao danh sach L:\n");
                processListhead(L);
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
                } else {
                    del_After(&L, q);
                    printf("Da xoa nut sau sv co ma %d.\n", maTim);
                }
                break;

            case 9:
			    char K[30];
			    printf("Moi ban nhap ten/tu khoa sv can tim va xoa: ");
			    scanf(" %29[^\n]", K);
			    if (del_K(&L, K)) {
			        printf("Da xoa thanh cong sv co ten chua '%s'.\n", K);
			    } else {
			        printf("Khong tim thay sv nao co ten chua '%s'!\n", K);
			    }
			    break;

            case 10:
                printf("Thong tin sv da luu (tu dau):\n");
                processListhead(L);
                break;

            case 11:
                printf("Thong tin sv da luu (tu cuoi):\n");
                processListtail(L);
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
