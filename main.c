#include <stdio.h>
#include <stdlib.h>


int saglik = 100;
int enerji = 100;
int yemek_sayisi = 0;
int shelter = 0;

void durum();
void avlan();
void s_shelter();
void dinlen();
void tehlike_serisi();
void sifreli_ilerleme();

int main() {
    char komut;

    srand(1);


    printf("Hayatta Kalma Simulasyonu \n");
    printf("Komutlarla Ilerle \n\n");

    do {
        printf("KOMUT GIR : (A/S/R/E/F/P/X):");
        scanf(" %c", &komut);


        switch (komut) {
            case 'A':
                avlan();
                break;
            case 'S':
                s_shelter();
                break;
            case 'R':
                dinlen();
                break;
            case 'E':
                printf(">> ENVANTER GÖRÜNTÜLENİYOR\n");
                durum();
                break;

            case 'F':
                tehlike_serisi();
                break;
            case 'P':
                sifreli_ilerleme();
                break;
            case 'X':
                printf("\nSimülasyon Sona Erdi. Güle Güle!\n");
                break;
            default:
                printf("Gecersiz Komut Lütfen A, S, R, E, F, P veya X kullanın.\n");
        }

        if (saglik <= 0) {
            printf("\n!!! SAĞLIK SIFIRLANDI. HAYATTA KALAMADIN. OYUN BİTTİ !!!\n");
            komut = 'X';
        }
    }
    while (komut != 'X');

    return 0;
}

void durum() {
    printf("\n--Mevcut Durum--\n");
    printf("Sağlık: %d/100 | Enerji: %d/100 | Yemek: %d | Sığınak: %s\n",
       saglik, enerji, yemek_sayisi, shelter ? "BULUNDU (Korunaklı)" : "BULUNMADI (Tehlikede)");
}

void avlan() {
    printf(">> AVLANIYORSUN...\n");

    int enerji_kaybı = (rand() % 10) + 5;
    enerji -= enerji_kaybı;
    printf("Enerji Kaybı: -%d\n", enerji_kaybı);

    if (enerji <= 0) {
        printf("Çok yorgunsun, avlanamadın.\n");
        enerji = 0;
        return;
    }

    int basarı_sansi = rand() % 100;

    if ((basarı_sansi > 50) && (enerji > 20)) {
        int kazanılan_yemek = (rand() % 3) + 1;
        yemek_sayisi += kazanılan_yemek;
        printf("Başarılı bir av! +%d Yemek kazandın.\n", kazanılan_yemek);
    }
    else if ((basarı_sansi < 15) || (enerji <= 10)) {
        int can_kaybı = (rand() % 5) + 5;
        saglik -= can_kaybı;
        printf("Avlanma sırasında yaralandın! -%d Sağlık Kaybı.\n", can_kaybı);
    }
    else {
        printf("Bu sefer bir sey bulamadin. \n");
    }
    if (saglik < 0) saglik = 0;
    if (enerji < 0) enerji = 0;
}
void s_shelter() {
    printf(">> Siginak Ariyorsun..\n");

    if (shelter == 1) {
        printf("Zaten siginagin var.\n");
        return;
    }

    int arama_sansi = rand() % 100;
    if (arama_sansi > 70) {
        shelter = 1;
        printf("Kullanışlı ve korunaklı bir sığınak buldun! Artık güvendesin.\n");
    }
    else if (arama_sansi > 30) {
        printf("Ufak bir barınak buldun ama çok güvenli değil.\n");
    }
    else {
        printf("Arama başarısız oldu.\n");
        enerji -= 5;
        if (enerji < 0) enerji = 0;
    }
}

void dinlen() {
    printf(">> Dinleniyorsun...\n");

    int enerji_artisi = 20;
    int saglik_artisi = 10;

    if (shelter) {
        enerji_artisi += 10;
        saglik_artisi += 10;
        printf("Siginakta oldugun icin daha iyi dinlendin.\n");
    }

    enerji += enerji_artisi;
    saglik += saglik_artisi;

    printf("+%d Enerji, +%d Saglik Kazandin", enerji_artisi, saglik_artisi);

    if (enerji > 100) enerji = 100;
    if (saglik > 100) saglik = 100;

    if (yemek_sayisi > 0) {
        yemek_sayisi--;
        printf(" Yemek Harcandi\n");
    }
    else {
        saglik -= 5;
        printf("Yemek yiyemedigin icin sagligini kaybettin.\n");
    }
    if (saglik < 0) saglik = 0;
}

void tehlike_serisi() {
    printf(">> TEHLİKE SERİSİ BAŞLADI!\n");


    for (int i = 1; i <= 3; i++) {

        printf("\n--- Tehlike Dalgası %d ---\n", i);

        // Her dongude farkli sonuc almasini saglamka icin random kodu
        int tehlike_tipi = rand() % 3;


        if (tehlike_tipi == 0) {
            int kayıp = (rand() % 10) + 5;
            saglik -= kayıp;
            enerji -= kayıp / 2;
            printf("Hasar aldın. -%d Sağlık ve -%d Enerji.\n", kayıp, kayıp / 2);
        } else if (tehlike_tipi == 1) {
            if (enerji > 30) {
                enerji -= 15;
                printf("Kaçarak tehlikeyi atlattın. -15 Enerji.\n");
            } else {
                saglik -= 8;
                printf("Çok yavaşsın, kaçamadın! -8 Sağlık.\n");
            }
        } else {
            if (yemek_sayisi > 0) {
                yemek_sayisi--;
                printf("Yemeğini feda ettin. -1 Yemek.\n");
            } else {
                saglik -= 5;
                printf("Yiyecek yok! -5 Sağlık.\n");
            }
        }

        if (saglik <= 0) {
            printf("Çok fazla hasar aldın. Tehlike serisi sona erdi.\n");
            saglik = 0;
            break;
        }
    }
}

void sifreli_ilerleme() {
    char sifre;

    printf("Sifreli bir kapiyla karsilastin.(0-9 arasi bir rakam)\n");

    do {
        printf(">> Sifreyi Girin : \n");
        scanf(" %c", &sifre);
        if (sifre != '1') {
            printf("Hatali sifre girdiniz,\n");
        }
    }
    while (sifre != '1');
    printf("Tebrikler kapiyi gectiniz.\n");
}