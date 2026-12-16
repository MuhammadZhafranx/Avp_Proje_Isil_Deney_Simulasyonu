#include <stdio.h>
#include <stdlib.h>

#define C_SU 4186.0
#define MALZEME_SAYISI 8

void satirdakiYeniSatiriSil(char *metin);
void ekraniTemizle(void);
void tutanakBasligiYazdir(const char *muhendisAd, const char *sicilNo);
void menuyeDonBekle(void);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);

void deney1_IsiMiktari(const char **malzemeler, const double *ozgulIsi, const double *m, const double *deltaT, const char *muhendisAd, const char *sicilNo);
void deney2_SicaklikDegisimi(const char **malzemeler, const double *ozgulIsi, const double *Q, const double *m, const char *muhendisAd, const char *sicilNo);
void deney3_KutleOlcum(const char **malzemeler, const double *ozkutle, const double *V, const char *muhendisAd, const char *sicilNo);
void deney4_IsiSigasi(const char **malzemeler, const double *ozkutle, const double *ozgulIsi, const double *V, const char *muhendisAd, const char *sicilNo);
void deney5_BoycaUzama(const char **malzemeler, const double *uzamaKatsayisi, const double *L0, const double *deltaT, const char *muhendisAd, const char *sicilNo);
void deney6_HacimceGenlesme(const char **malzemeler, const double *uzamaKatsayisi, const double *V0, const double *deltaT, const char *muhendisAd, const char *sicilNo);
void deney7_IsiIletimi(const char **malzemeler, const double *isiIletkenligi, const double *A, const double *d, const double *T1, const double *T2, const char *muhendisAd, const char *sicilNo);
void deney8_IsiticiSuresi(const char **malzemeler, const double *ozgulIsi, const double *m, const double *deltaT, const double *P, const char *muhendisAd, const char *sicilNo);
void deney9_IsilDenge(const char **malzemeler, const double *ozgulIsi, const double *m1, const double *T1, const double *m2, const double *T2, const char *muhendisAd, const char *sicilNo);

int main(void) {

    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };

    double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };

    double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };

    double uzamaKatsayisi[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };

    double isiIletkenligi[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAd[100];
    char sicilNo[50];
    int secim = -1;
    int yapilanDeneySayisi = 0;
    int uyariDurumu = 0;
    int c;

    double m, deltaT, Q, V, L0, V0, A, d, T1, T2, P, m1, m2;

    ekraniTemizle();
    printf("============================================================\n");
    printf("   MALZEME LABORATUVARI ISIL DENEY SIMULASYON SISTEMI\n");
    printf("============================================================\n");

    printf("Muhendis Adi Soyadi : ");
    fgets(muhendisAd, 100, stdin);
    satirdakiYeniSatiriSil(muhendisAd);

    printf("Laboratuvar Sicil No: ");
    fgets(sicilNo, 50, stdin);
    satirdakiYeniSatiriSil(sicilNo);

    printf("\nMenuye gecmek icin Enter tusuna basiniz...");
    while ((c = getchar()) != '\n' && c != EOF);

    while (secim != 0) {
        ekraniTemizle();
        printf("============================================================\n");
        printf("   MALZEME LABORATUVARI ISIL DENEY SIMULASYON SISTEMI\n");
        printf("============================================================\n");

        printf("\n==================== DENEY MENUSU ==========================\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis ve Oturum Ozeti\n");
        printf("============================================================\n");

        if (uyariDurumu == 1) {
            printf("\n[UYARI] Gecersiz giris! Lutfen 0 ile 9 arasinda bir sayi giriniz.\n");
            uyariDurumu = 0;
        } else if (uyariDurumu == 2) {
            printf("\n[UYARI] Menu disi secim yaptiniz! Lutfen 0 ile 9 arasinda bir deger giriniz.\n");
            uyariDurumu = 0;
        }

        printf("Seciminiz (0-9): ");

        if (scanf("%d", &secim) != 1) {
            while (getchar() != '\n');
            uyariDurumu = 1;
            secim = -1;
            continue;
        }

        switch (secim) {
            case 1:
                printf("\nCismin kutlesini giriniz (m, kg)          : ");
                scanf("%lf", &m);
                m = (m < 0.0) ? -m : m;

                printf("Sicaklik degisimini giriniz (deltaT, °C)  : ");
                scanf("%lf", &deltaT);

                deney1_IsiMiktari(malzemeler, ozgulIsi, &m, &deltaT, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 2:
                printf("\nCisme verilen isiyi giriniz (Q, J) : ");
                scanf("%lf", &Q);

                do {
                    printf("Cismin kutlesini giriniz (m, kg)   : ");
                    scanf("%lf", &m);
                    m = (m < 0.0) ? -m : m;
                    if (m == 0.0) {
                        printf("[UYARI] Kutle 0 kg olamaz! Lutfen kutleyi yeniden giriniz.\n");
                    }
                } while (m == 0.0);

                deney2_SicaklikDegisimi(malzemeler, ozgulIsi, &Q, &m, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 3:
                printf("\nNumunenin hacmini giriniz (V, m^3) : ");
                scanf("%lf", &V);
                V = (V < 0.0) ? -V : V;

                deney3_KutleOlcum(malzemeler, ozkutle, &V, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 4:
                printf("\nNumunenin hacmini giriniz (V, m^3) : ");
                scanf("%lf", &V);
                V = (V < 0.0) ? -V : V;

                deney4_IsiSigasi(malzemeler, ozkutle, ozgulIsi, &V, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 5:
                printf("\nCubugun ilk boyunu giriniz (L0, m)        : ");
                scanf("%lf", &L0);
                L0 = (L0 < 0.0) ? -L0 : L0;

                printf("Sicaklik degisimini giriniz (deltaT, °C)  : ");
                scanf("%lf", &deltaT);

                deney5_BoycaUzama(malzemeler, uzamaKatsayisi, &L0, &deltaT, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 6:
                printf("\nCismin ilk hacmini giriniz (V0, m^3)      : ");
                scanf("%lf", &V0);
                V0 = (V0 < 0.0) ? -V0 : V0;

                printf("Sicaklik degisimini giriniz (deltaT, °C)  : ");
                scanf("%lf", &deltaT);

                deney6_HacimceGenlesme(malzemeler, uzamaKatsayisi, &V0, &deltaT, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 7:
                printf("\nLevhanin yuzey alanini giriniz (A, m^2)  : ");
                scanf("%lf", &A);
                A = (A < 0.0) ? -A : A;

                do {
                    printf("Levhanin kalinligini giriniz (d, m)     : ");
                    scanf("%lf", &d);
                    d = (d < 0.0) ? -d : d;
                    if (d == 0.0) {
                        printf("[UYARI] Kalinlik 0 m olamaz! Lutfen kalinligi yeniden giriniz.\n");
                    }
                } while (d == 0.0);

                printf("Sicak taraf sicakligini giriniz (T1, °C) : ");
                scanf("%lf", &T1);

                printf("Soguk taraf sicakligini giriniz (T2, °C) : ");
                scanf("%lf", &T2);

                deney7_IsiIletimi(malzemeler, isiIletkenligi, &A, &d, &T1, &T2, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 8:
                printf("\nCismin kutlesini giriniz (m, kg)             : ");
                scanf("%lf", &m);
                m = (m < 0.0) ? -m : m;

                do {
                    printf("Istenen sicaklik artisini giriniz (deltaT, °C): ");
                    scanf("%lf", &deltaT);
                    if (deltaT < 0.0) {
                        printf("[UYARI] Isitici sogutma yapamaz! Pozitif veya 0 giriniz.\n");
                    }
                } while (deltaT < 0.0);

                do {
                    printf("Isiticinin gucunu giriniz (P, W)             : ");
                    scanf("%lf", &P);
                    P = (P < 0.0) ? -P : P;
                    if (P == 0.0) {
                        printf("[UYARI] Isitici gucu 0 W olamaz! Lutfen gucu yeniden giriniz.\n");
                    }
                } while (P == 0.0);

                deney8_IsiticiSuresi(malzemeler, ozgulIsi, &m, &deltaT, &P, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 9:
                do {
                    printf("\nMalzeme kutlesini giriniz (m1, kg) : ");
                    scanf("%lf", &m1);
                    m1 = (m1 < 0.0) ? -m1 : m1;

                    printf("Suyun kutlesini giriniz (m2, kg)   : ");
                    scanf("%lf", &m2);
                    m2 = (m2 < 0.0) ? -m2 : m2;

                    if (m1 == 0.0 && m2 == 0.0) {
                        printf("[UYARI] m1 ve m2 ayni anda 0 olamaz! Iki degeri de yeniden giriniz.\n");
                    }
                } while (m1 == 0.0 && m2 == 0.0);

                printf("Malzemenin ilk sicakligi (T1, °C)  : ");
                scanf("%lf", &T1);

                printf("Suyun ilk sicakligi (T2, °C)       : ");
                scanf("%lf", &T2);

                deney9_IsilDenge(malzemeler, ozgulIsi, &m1, &T1, &m2, &T2, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;

            case 0:
                ekraniTemizle();
                printf("============================================================\n");
                printf("   MALZEME LABORATUVARI ISIL DENEY SIMULASYON SISTEMI\n");
                printf("============================================================\n");
                printf("\n============================================================\n");
                printf("OTURUM OZETI\n");
                printf("Muhendis              : %s (Sicil No: %s)\n", muhendisAd, sicilNo);
                printf("Yapilan Deney Sayisi  : %d\n", yapilanDeneySayisi);
                printf("Program sonlandirildi. Iyi calismalar dileriz.\n");
                printf("============================================================\n");
                break;

            default:
                uyariDurumu = 2;
                break;
        }
    }

    return 0;
}

void satirdakiYeniSatiriSil(char *metin) {
    char *ptr = metin;
    while (*ptr != '\0') {
        if (*ptr == '\n') {
            *ptr = '\0';
            break;
        }
        ptr++;
    }
}

void ekraniTemizle(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void tutanakBasligiYazdir(const char *muhendisAd, const char *sicilNo) {
    ekraniTemizle();
    printf("============================================================\n");
    printf("   MALZEME LABORATUVARI ISIL DENEY SIMULASYON SISTEMI\n");
    printf("============================================================\n");
    printf("\n------------------------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis : %s\n", muhendisAd);
    printf("Sicil No : %s\n", sicilNo);
    printf("------------------------------------------------------------\n");
}

void menuyeDonBekle(void) {
    int c;
    printf("\nMenuye donmek icin Enter tusuna basiniz...");
    while ((c = getchar()) != '\n' && c != EOF);
    while ((c = getchar()) != '\n' && c != EOF);
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void deney1_IsiMiktari(const char **malzemeler, const double *ozgulIsi, const double *m, const double *deltaT, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 1 : Isi Miktari (m = %.2f kg, deltaT = %.2f °C)\n\n", *m, *deltaT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(ozgulIsi + i)) * (*deltaT);

        if (*deltaT < 0.0) {
            printf("%-10s : Q = %10.2f J  (cisim isi verdi)\n", *(malzemeler + i), *(sonuclar + i));
        } else if (*deltaT > 0.0) {
            printf("%-10s : Q = %10.2f J  (cisim isi aldi)\n", *(malzemeler + i), *(sonuclar + i));
        } else {
            printf("%-10s : Q = %10.2f J  (isi alisverisi olmadi)\n", *(malzemeler + i), *(sonuclar + i));
        }
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f J)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f J)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney2_SicaklikDegisimi(const char **malzemeler, const double *ozgulIsi, const double *Q, const double *m, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n\n", *Q, *m);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(ozgulIsi + i)));

        if (*(sonuclar + i) > 0.0) {
            printf("%-10s : deltaT = %8.2f °C  (sicaklik artti)\n", *(malzemeler + i), *(sonuclar + i));
        } else if (*(sonuclar + i) < 0.0) {
            printf("%-10s : deltaT = %8.2f °C  (sicaklik azaldi)\n", *(malzemeler + i), *(sonuclar + i));
        } else {
            printf("%-10s : deltaT = %8.2f °C  (sicaklik degismedi)\n", *(malzemeler + i), *(sonuclar + i));
        }
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f °C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f °C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney3_KutleOlcum(const char **malzemeler, const double *ozkutle, const double *V, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 3 : Kutle Olcumu (V = %.4f m^3)\n\n", *V);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(ozkutle + i)) * (*V);
        printf("%-10s : m = %10.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f kg)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f kg)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney4_IsiSigasi(const char **malzemeler, const double *ozkutle, const double *ozgulIsi, const double *V, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double kutle;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 4 : Isi Sigasi (V = %.4f m^3)\n\n", *V);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        kutle = (*(ozkutle + i)) * (*V);
        *(sonuclar + i) = kutle * (*(ozgulIsi + i));
        printf("%-10s : C = %10.2f J/K  (m = %.2f kg)\n", *(malzemeler + i), *(sonuclar + i), kutle);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f J/K)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f J/K)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney5_BoycaUzama(const char **malzemeler, const double *uzamaKatsayisi, const double *L0, const double *deltaT, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double deltaL_metre, sonBoy;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 5 : Boyca Uzama (L0 = %.2f m, deltaT = %.2f °C)\n\n", *L0, *deltaT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        deltaL_metre = (*L0) * (*(uzamaKatsayisi + i)) * (*deltaT);
        sonBoy = (*L0) + deltaL_metre;
        *(sonuclar + i) = deltaL_metre * 1000.0;

        printf("%-10s : deltaL = %8.2f mm | L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), sonBoy);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney6_HacimceGenlesme(const char **malzemeler, const double *uzamaKatsayisi, const double *V0, const double *deltaT, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double deltaV_m3;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 6 : Hacimce Genlesme (V0 = %.4f m^3, deltaT = %.2f °C)\n\n", *V0, *deltaT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        deltaV_m3 = (*V0) * (3.0 * (*(uzamaKatsayisi + i))) * (*deltaT);
        *(sonuclar + i) = deltaV_m3 * 1000000.0;
        printf("%-10s : deltaV = %10.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f cm^3)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f cm^3)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney7_IsiIletimi(const char **malzemeler, const double *isiIletkenligi, const double *A, const double *d, const double *T1, const double *T2, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 7 : Isi Iletimi (A = %.2f m^2, d = %.4f m, T1 = %.2f °C, T2 = %.2f °C)\n\n", *A, *d, *T1, *T2);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(isiIletkenligi + i)) * (*A) * ((*T1) - (*T2))) / (*d);
        printf("%-10s : P = %10.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f W)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f W)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney8_IsiticiSuresi(const char **malzemeler, const double *ozgulIsi, const double *m, const double *deltaT, const double *P, const char *muhendisAd, const char *sicilNo) {
    int i, dakika, maxIndis, minIndis;
    double kalanSaniye;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 8 : Isitici Suresi (m = %.2f kg, deltaT = %.2f °C, P = %.2f W)\n\n", *m, *deltaT, *P);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*m) * (*(ozgulIsi + i)) * (*deltaT)) / (*P);
        dakika = (int)(*(sonuclar + i)) / 60;
        kalanSaniye = *(sonuclar + i) - (dakika * 60);

        printf("%-10s : t = %8.2f s  (%d dk : %.2f sn)\n", *(malzemeler + i), *(sonuclar + i), dakika, kalanSaniye);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}

void deney9_IsilDenge(const char **malzemeler, const double *ozgulIsi, const double *m1, const double *T1, const double *m2, const double *T2, const char *muhendisAd, const char *sicilNo) {
    int i, maxIndis, minIndis;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayirma basarisiz!\n");
        return;
    }

    tutanakBasligiYazdir(muhendisAd, sicilNo);
    printf("Deney 9 : Isil Denge (m1 = %.2f kg, T1 = %.2f °C, m2 = %.2f kg, T2 = %.2f °C)\n", *m1, *T1, *m2, *T2);

    if (*T1 > *T2) {
        printf("Durum   : malzeme isi verdi, su isi aldi\n\n");
    } else if (*T1 < *T2) {
        printf("Durum   : su isi verdi, malzeme isi aldi\n\n");
    } else {
        printf("Durum   : isi alisverisi olmadi\n\n");
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (((*m1) * (*(ozgulIsi + i)) * (*T1)) + ((*m2) * C_SU * (*T2))) / (((*m1) * (*(ozgulIsi + i))) + ((*m2) * C_SU));
        printf("%-10s : T_son = %8.2f °C\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.2f °C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %-10s (%.2f °C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("------------------------------------------------------------\n");

    free(sonuclar);
    menuyeDonBekle();
}
