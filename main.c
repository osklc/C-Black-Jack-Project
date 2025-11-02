#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>

#define MAX_UZUNLUK 1024

const char* kart_turleri[] = {"Kupa", "Maça", "Karo", "Sinek"};
const char* kart_degerleri[] = {"As", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Vale", "Kýz", "Papaz"};




void ekran_temizle()
{
    printf("%s%s", "\033[H", "\033[2J");
    fflush(stdout);
}

int yukleme_ekrani()
{
	int i;
	for(i=0;i<22;i++)
	{
		usleep(70000);
		printf("*");
	}
}

int puan_hesapla(const char* isim)
{
	if (strcmp(isim, "2") >= 0 && strcmp(isim, "9") <= 0) 
	{
    	return atoi(isim);
	}
	
	if (strcmp(isim, "10") == 0 || strcmp(isim, "Vale") == 0 || strcmp(isim, "Kýz") == 0 || strcmp(isim, "Papaz") == 0)
	{
		return 10;
	}
	
	if (strcmp(isim, "As") == 0)
	{
		return 11; //Ýlk baþta 11 puan kabul et
	}
	return 0;
}

int rastgele_kart_cek()
{
	int rastgele_tur = rand() % 4; //0-3 arasý
	int rastgele_deger = rand() % 13; //0-12 arasý
	
	const char* secilen_tur = kart_turleri[rastgele_tur];
	const char* secilen_deger_adi = kart_degerleri[rastgele_deger];
	
	int puan = puan_hesapla(secilen_deger_adi);
	
	printf("\x1b[33m%s\x1b[0m %s (Puan: %d)", secilen_tur, secilen_deger_adi, puan);
	
    if (strcmp(secilen_deger_adi, "As") == 0) //As için özel durum
	{
        printf(" -> As, duruma göre 1 veya 11 puan olabilir.");
    }
    printf("\n");
    return puan;
}

void intro() 
{
	printf("\x1b[32m\n");
	printf("                  ..|'''.|       '||''|.   '||                  '||         ||                 '||                      \n");
	printf("                .|'     '         ||   ||   ||   ....     ....   ||  ..    ...  ....     ....   ||  ..                  \n");
	printf("                ||                ||'''|.   ||  '' .||  .|   ''  || .'      || '' .||  .|   ''  || .'                   \n");
	printf("                '|.      .        ||    ||  ||  .|' ||  ||       ||'|.      || .|' ||  ||       ||'|.                   \n");
	printf("                 ''|....'        .||...|'  .||. '|..'|'  '|...' .||. ||.    || '|..'|'  '|...' .||. ||.                 \n");
	printf("                                                                         .. |'                                          \n");
	printf("                                                                          ''                                            \n");
	printf("\x1b[0m");
}

void oyunun_amaci()
{
	printf("\x1b[33m\n");
	printf("                                                      OYUNUN AMACI                                                      \n");
	printf("\x1b[0m\n");
	
	printf("                 Toplam 21'i geçmeden kasadan daha fazla toplam elde etmek ve ortaya konan bahsi almak.                 \n\n");
}

void kurallar()
{
	printf("\x1b[33m\n");
	printf("                                                        KURALLAR                                                        \n");
	printf("\x1b[0m\n");
	
	printf("                                           !!!BURAYA KURALLAR EKLENÝLECEK!!!\n");
}

void puanlama()
{
	printf("\x1b[33m\n");
	printf("                                                        PUANLAMA                                                        \n");
	printf("\x1b[0m");
	
	printf("                                           _________________________________                                            \n");
	printf("                                          | Durum                    | Oran |                                           \n");
	printf("                                          |__________________________|______|                                           \n");
	printf("                                          | Eliniz kasa ile ayný ise | 1    |                                           \n");
	printf("                                          | Eliniz kasadan büyükse   | 1:1  |                                           \n");
	printf("                                          | Kasa 21'i geçtiyse       | 1:1  |                                           \n");
	printf("                                          | Eþit para                | 1:1  |                                           \n");
	printf("                                          | Elinizde Blackjack varsa | 3:2  |                                           \n");
	printf("                                          | Sigortayý kazandýysanýz  | 2:1  |                                           \n");
	printf("                                          |__________________________|______|                                           \n");
}

void menu()
{
	char menu_secim[MAX_UZUNLUK];
	int i=1;
	intro();
	
	do
	{
		printf("\x1b[35m\n");
		printf("\x1b[1m");
		printf("                                                    MENU SEÇÝM EKRANI                                                   \n");
		printf("\x1b[0m");
		printf("\x1b[36m");
		printf("1. ");
		printf("\x1b[0m");
		printf("Oyunun Amacý Hakkýnda\n");
		
		printf("\x1b[36m");
		printf("2. ");
		printf("\x1b[0m");
		printf("Kurallar\n");
		
		printf("\x1b[36m");
		printf("3. ");
		printf("\x1b[0m");
		printf("Puanlama\n");
		
		printf("\x1b[36m");
		printf("4. ");
		printf("\x1b[0m");
		printf("Oyunu Baþlat\n");
		
		printf("\x1b[36m");
		printf("5. ");
		printf("\x1b[0m");
		printf("Çýkýþ\n");
		
		printf("\nLütfen menü seçimi yapýnýz: ");
		fgets(menu_secim,MAX_UZUNLUK,stdin);
		menu_secim[strcspn(menu_secim, "\n")] = '\0';
		
		if(strcmp(menu_secim, "1") != 0 && strcmp(menu_secim, "2") != 0 && strcmp(menu_secim, "3") != 0 && strcmp(menu_secim, "4") != 0 && strcmp(menu_secim, "5") != 0)
		
		{
			ekran_temizle();
			intro();
			printf("\x1b[31m");
			printf("\nHATA: ");
			printf("\x1b[0m");
			printf("Geçersiz Giriþ Yaptýnýz. Lütfen Tekrar Deneyin.");
		}
		else if (strcmp(menu_secim,"1")==0)
		{
			ekran_temizle();
			intro();
			oyunun_amaci();
		}
		else if (strcmp(menu_secim,"2")==0)
		{
			ekran_temizle();
			intro();
			kurallar();
		}
		else if (strcmp(menu_secim,"3")==0)
		{
			ekran_temizle();
			intro();
			puanlama();
		}
		else if (strcmp(menu_secim,"4")==0)
		{
			ekran_temizle();
			intro();
			i=0;
		}
		
		else if (strcmp(menu_secim,"5")==0) //Programý sonlandýrma
		{
			printf("Çýkýþ yapýlýyor...", menu_secim);
			exit(0);
		}
			
	}while(i);
}

int main()
{
	setlocale(LC_ALL,"Turkish"); //Türkçe yapma
	srand(time(NULL));
	int i,j;
	int k=1; 
	
	menu(); //menu fonksiyonu
	
	printf("Ýlk iki kart çekiliyor\n");
	yukleme_ekrani();
	printf("\n1. Çekilen Kart: ");
	int kart1_puan = rastgele_kart_cek();
	printf("2. Çekilen Kart: ");
	int kart2_puan = rastgele_kart_cek();
	int toplam_oyuncu_puan = kart1_puan + kart2_puan;
	
	printf("**********************");
	printf("\nOyuncu Toplam Puaný: %d\n", toplam_oyuncu_puan);
	
	printf("\nKasanýn Açýk Kartý: ");
	int kasakart1_puan = rastgele_kart_cek();
	//printf("\nKasanýn Açýk Kartýnýn Puaný: %d\n",kasakart1_puan); //test için
	
	if(toplam_oyuncu_puan == 21)
	{
		printf("Blackjack");
	}
	
	sleep(1);
	
	do
	{
		char secim[MAX_UZUNLUK];
		printf("\nNe yapmak istersiniz? (1: Kart Çek [Hit], 2: Dur [Stand]):");
		fgets(secim,MAX_UZUNLUK,stdin);
		secim[strcspn(secim, "\n")] = '\0';
		if(strcmp(secim,"1")!=0 && strcmp(secim,"2")!=0)
		{
			printf("\x1b[31m");
			printf("HATA: ");
			printf("\x1b[0m");
			printf("Geçersiz Giriþ Yaptýnýz. Lütfen Tekrar Deneyin.\n");
			
		}
		else if(strcmp(secim,"1")==0)
		{
			printf("Yeni kart çekiliyor...");
			int kart3_puan = rastgele_kart_cek();
			int toplam_oyuncu_puan = kart1_puan + kart2_puan + kart3_puan;
			printf("**********************");
			printf("\nOyuncu Toplam Puaný: %d\n", toplam_oyuncu_puan);
			
			if(toplam_oyuncu_puan == 21)
			{
				printf("Oyuncu Blackjack");
				j=0;
			}
			
			j=0;
		}
		else if(strcmp(secim,"2")==0)
		{
			printf("Kasanýn 2. Kartý: ");
			int kasakart2_puan = rastgele_kart_cek();
			int toplam_kasa_puan = kasakart1_puan + kasakart2_puan;
			if (toplam_kasa_puan == 21)
			{
				printf("Kasa Blackjack");
			}
			do
			{
				if (toplam_kasa_puan<17)
				{
					printf("Kasa yeni kart çekiyor...");
					yukleme_ekrani();
					toplam_kasa_puan += rastgele_kart_cek();
				}
				k=0;
				
			}while(k);
			
			printf("\nKasanýn Toplam Puaný: %d\n", toplam_kasa_puan);
			
			if(toplam_kasa_puan==toplam_oyuncu_puan)
			{
				printf("DRAW");
			}
			else if(toplam_kasa_puan>toplam_oyuncu_puan)
			{
				printf("Kasa Kazanýr.");
			}
			else
			{
				printf("Oyuncu Kazanýr.");
			}
			
			
			j=0;
		}
		
	}while(j);
	
	
	
	
	
	
	printf("\nBuradan devam edecek"); //Debug için
	
}
