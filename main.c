/*
 * ----------------------------------------------------------------------------
 * Proje İsmi    : Konsol Tabanlı Tetris Oyunu
 * Dosya İsmi    : main.c
 * Yazar (Author): Gürsel Uyanık
 * Tarih         : 28.12.2025
 *
 * Açıklama      : 
 * Bu proje, C programlama dili ile geliştirilmiş matris tabanlı bir Tetris
 * simülasyonudur. Program; 10 farklı blok tipinin tanımlanmasını, rastgele
 * blok üretimini, çarpışma (collision) kontrollerini ve satır silme/puanlama
 * algoritmalarını içerir.
 * * Özellikler:
 * - Dinamik oyun döngüsü ve oyun içi menü sistemi.
 * - En yüksek skor (High Score) takibi.
 * - Kullanıcı girdilerine göre blok döndürme ve yerleştirme mantığı.
 * - Oyun kuralları ve bilgilendirme ekranları.
 * ----------------------------------------------------------------------------
 */

#include <stdio.h> //printf ve scanf icin kutuphane
#include <stdlib.h> // random icin kutuphane
#include <time.h> // random icin kutuphane

int main(void)
{
    int i, j, k, l, tur, bayrak;
    int rastgele, rastgeleyedek = 0;
    int taban, tabangecici, kenar, satir, satiryedek, sutun, yerlesmekenar;
    int oyundeger = 0, yuksekskor = 0, puan;
    int menudeger, skormenudeger, kurallarmenudeger;
    int exitmenu = 0, exitoyun, exitoyunici, blokexit, exitkenar, exitkurallar , exitskor; //Degisken Tanimlamalari
    char oyunblok [5][5]; //Secilen blok verisi kaydi icin bir char matrisi
    char oyunblokyedek [5][5]; //oyunblok verisi uzerinde degisiklik yaparken kullanmak icin ikinci bir char matrisi
    char blok1 [2][2] = {
        {'x','x'},
        {'x','x'}
    };

    char blok2 [3][1] = {
        {'x'},
        {'x'},
        {'x'}
    };

    char blok3 [1][3] = {
        {'x','x','x'}
    };

    char blok4 [2][3] = {
        {'_','x','x'},
        {'x','x','_'}
    };

    char blok5 [3][2] = {
        {'x','_'},
        {'x','_'},
        {'x','x'}
    };

    char blok6 [1][1] = {
        {'x'}
    };

    char blok7 [2][1] = {
        {'x'},
        {'x'}
    };
    char blok8 [3][2] = {
        {'x','_'},
        {'x','x'},
        {'x','_'}
    };
    char blok9 [2][3] = {
        {'x','_','x'},
        {'x','x','x'}
    };
    char blok10 [3][3] = {
        {'_','x','_'},
        {'x','x','x'},
        {'_','x','_'}
    }; //Blok tanimlamalari

    while (exitmenu == 0)
    {
        exitoyun = 0;
        exitoyunici = 0;
        blokexit = 0;
        exitkenar = 0;
        exitskor = 0;
        exitkurallar = 0; //Her menu donusunde menu deger sifirlamasi 
        printf("\n1 . Tetris Oyna\n2 . En Yuksek Skor\n3 . Kurallar\n4 . Cikis\n");
        printf("\nYapmak istediginiz eylemin basindaki sayiyi giriniz: ");
        scanf("%d",&menudeger); // Elde edilen deger ile hangi menuye girilecegine karar verilir
        if(menudeger == 1)
        {
            while(exitoyun == 0) //Oyun menusunde kalmak icin while dongusu
            {
                srand(time(0)); //Random komutu icin tanimlama
                printf("\nOyun baslatilmistir.\n");
                puan = 0; //Her oyun baslangici puan sifirlanir
                printf("\nTetrisin boyut bilgilerini giriniz.\n");
                printf("\nTaban boyutu giriniz: ");
                scanf("%d", &taban); //Tetrisin taban boyut bilgisi alma
                printf("\nKenar boyutu giriniz: ");
                scanf("%d", &kenar); //Tetrisin kenar (satir) boyut bilgisini alma
                kenar +=1; //En alt kisma bir ek taban eklenecegi icin kenar sayisi bir arttirma
                char tetris [kenar] [taban]; //Tetris matrisi olusturma
                for (i = 0; i < kenar-1 ; i++)
                {
                    for (j = 0; j < taban; j++)
                    {
                        tetris[i][j] = '_'; //Tetrisin tum indislerini alt cizgi ile doldurma
                    }
                }
                for (j = 0; j < taban; j++)
                {
                    tetris[kenar-1][j] = 'x'; // Tetrisin en alt satirini x ile doldurma
                }
                for (i = 0; i < kenar; i++)
                {
                    for (j = 0; j < taban; j++)
                    {
                        printf("%c", tetris[i][j]); // Tetris icindeki degerleri yazdirma
                    }
                    printf("\n"); // Her satir arasi bosluk birakma
                }
                char tetrisyedek [kenar] [taban]; // Onceki durumu gostermek icin kullanılacak yedektetris tanimi
                for (i = 0; i < kenar; i++)
                {
                    for (j = 0; j < taban; j++)
                    {
                        tetrisyedek[i][j] = tetris[i][j]; // Tetris ve yedektetrisi esitleme
                    }
                }
                while (exitoyunici == 0)
                {
                    rastgele = rand() % 10; //Rastgele sayi atama
                    rastgele += oyundeger; //Rastgele sayiya kullanicinin onceki tur girdigi deger eklenir
                    rastgele = rastgele % 10; //Rastgele sayinin 9'dan buyuk olmasi durumuna karsi 9'dan kalani alinir
                    while (rastgele == rastgeleyedek) //Onceki turdaki sayi ile ayni olup olmadiginin kontrolu, farkli olana kadar rastgele atama yapmaya devam eder
                    {
                        rastgele = rand() % 10;
                        rastgele += oyundeger;
                        rastgele = rastgele % 10;
                    }
                    if (rastgele == 0) //blok1 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                printf("%c", blok1[i][j]); //blok1 yazdirma
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 0; //Sonraki tur 0 gelmesini engellemek icin yedek'e 0 atama
                        satir = 2; //Blogun satir sayisi
                        sutun = 2; //Blogun sutun sayisi
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                oyunblok [i][j] = blok1[i][j]; //oyunblok matrisinindeki gereken yerlere blok1 matrisini koyma
                            }
                        }
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                            oyunblokyedek [i][j] = blok1[i][j]; //yedek bloga gereken atamalari yapma
                            }
                        }
                    }
                    else if (rastgele == 1) //blok2 icin atama (blok1 ile aynı hepsi)
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                printf("%c", blok2[i][j]); 
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 1; 
                        satir = 3;
                        sutun = 1; 
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                oyunblok [i][j] = blok2[i][j];
                            }
                        }
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                oyunblokyedek [i][j] = blok2[i][j];
                            }
                        }
                    }
                    else if (rastgele == 2) //blok3 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 1; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                printf("%c", blok3[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 2;
                        satir = 1;
                        sutun = 3;
                        for (i = 0; i < 1; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblok [i][j] = blok3[i][j];
                            }
                        }
                        for (i = 0; i < 1; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblokyedek [i][j] = blok3[i][j];
                            }
                        }
                    }
                    else if (rastgele == 3) //blok4 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                printf("%c", blok4[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 3;
                        satir = 2;
                        sutun = 3;
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblok [i][j] = blok4[i][j];
                            }
                        }
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblokyedek [i][j] = blok4[i][j];
                            }
                        }
                    }
                    else if (rastgele == 4) //blok5 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                printf("%c", blok5[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 4;
                        satir = 3;
                        sutun = 2;
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                oyunblok [i][j] = blok5[i][j];
                            }
                        }
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                oyunblokyedek [i][j] = blok5[i][j];
                            }
                        }
                    }
                    else if (rastgele == 5) //blok6 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 1; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                printf("%c", blok6[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 5;
                        satir = 1;
                        sutun = 1;
                        for (i = 0; i < 1; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                oyunblok [i][j] = blok6[i][j];
                            }
                        }
                        for (i = 0; i < 1; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                oyunblokyedek [i][j] = blok6[i][j];
                            }
                        }   
                    }
                    else if (rastgele == 6) //blok7 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                printf("%c", blok7[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 6;
                        satir = 2;
                        sutun = 1;
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                oyunblok [i][j] = blok7[i][j];
                            }
                        }
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 1; j++)
                            {
                                oyunblokyedek [i][j] = blok7[i][j];
                            }
                        }
                    }
                    else if (rastgele == 7) //blok8 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                printf("%c", blok8[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 7;
                        satir = 3;
                        sutun = 2;
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                oyunblok [i][j] = blok8[i][j];
                            }
                        }
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 2; j++)
                            {
                                oyunblokyedek [i][j] = blok8[i][j];
                            }
                        }
                    }
                    else if (rastgele == 8) //blok9 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                printf("%c", blok9[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 8;
                        satir = 2;
                        sutun = 3;
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblok [i][j] = blok9[i][j];
                            }
                        }
                        for (i = 0; i < 2; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblokyedek [i][j] = blok9[i][j];
                            }
                        }
                    }
                    else if (rastgele == 9) //blok10 icin atama
                    {
                        printf("\nBu turdaki blok: \n");
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                printf("%c", blok10[i][j]);
                            }
                            printf("\n");
                        }
                        rastgeleyedek = 9;
                        satir = 3;
                        sutun = 3;
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblok [i][j] = blok10[i][j];
                            }
                        }
                        for (i = 0; i < 3; i++)
                        {
                            for (j = 0; j < 3; j++)
                            {
                                oyunblokyedek [i][j] = blok10[i][j];
                            }
                        }
                    }
                    while (blokexit == 0) //Oyunun kendisine giris
                    {
                        printf("\nDeger:\t");
                        scanf("%d",&oyundeger); //Kullanici cikmak mi dondurmek mi yoksa yerlestirme mi istiyor, sayi ile kontrol icin kullanicidan veri alma
                        oyundeger -= 1; //indisler 0'dan basladigi icin 1 cikararak islem yapıyorum
                        tabangecici = taban; //Birden fazla sutunu olan bloklarin yerlesiminde sorun olmamasi icin taban degiskenini gecici bir yere atiyorum
                        tabangecici -= sutun-1; //Gecici degiskenden sutun sayisinin 1 eksigi cikarilarak kullanicinin o tur en fazla hangi degeri yazabilecegine karar verdim
                        if (oyundeger == -1) // Kullanici 0 girmis demektir, cikis yapılır
                        {
                            exitoyunici = 1;
                            exitoyun = 1;
                            blokexit = 1;
                        }
                        else if (oyundeger < -1) //Kullanici negatif bir deger girmistir, dondurme islemi yapılır
                        {
                            tur = (oyundeger*(-1)) - 1; //Negatif sayi once pozitif yapılır ve sonra 1 cikarilir (-1 degeri -2 olarak gelir mesela, o yuzden) Bu sayede tur sayisi elde edilir
                            for (k = 0; k < tur; k++) // Tur sayisi kadar islem yapilacak
                            {
                                satiryedek = satir; //Satir ile islem yapmamiz gerecek. Satir degerini degistirmemiz gerektigi icin yedek bir degiskene atıyoruz.
                                for (i = 0; i < satir; i++)
                                {
                                    for (j = 0; j < sutun; j++)
                                    {
                                        oyunblok[j][i] = oyunblokyedek[satiryedek-1][j]; //Birinci satirin elemanlar ikinci sutun olacak, digerleri de buna göre konum alacagi icin satiryedek-1 ile basliyoruz degisken atamaya. Yedek bloktaki verileri kullanarak oyun blok'un yerlerinde degistirme yapiyoruz
                                    }
                                    satiryedek-=1;
                                }
                                for (i = 0; i < sutun; i++)
                                {
                                    for (j = 0; j < satir; j++)
                                    {
                                        oyunblokyedek[i][j] = oyunblok[i][j]; //Yedek blok'u yeni blok ile esitleme
                                    }
                                }
                                satiryedek = satir; //Satir ve sutun degisimde satir verisini daha sonra kullanmak icin tutuyoruz
                                satir = sutun; //Satir verisi sutun verisini aliyor
                                sutun = satiryedek; //Sutun verisi satir verisini aliyor
                            }
                            printf("\nYeni blok:\n"); //Yeni blok'u ekrana yazdiriyoruz
                            for (i = 0; i < satir; i++)
                            {
                                for (j = 0; j < sutun; j++)
                                {
                                    printf("%c", oyunblok[i][j]);
                                }
                                printf("\n");
                            }
                        }
                        else if (0 <= oyundeger && oyundeger < tabangecici) //Kullanici 1 ile taban degeri arasinda deger girdiyse yerlestirme yapacaktir
                        {
                            exitkenar = 0; //Yerlesme yapilacak kenar (satir) bulmak için kullanilacak while dongusunde bayrak gorevi gorecek degisken
                            i = 0; //En üst satirdan baslama
                            k = satir-1; //Blok'un en alt satirina bakilacak ilk olarak
                            while (i < kenar && exitkenar == 0)
                            {
                                j = 0;
                                l = 0;
                                while (j < sutun && exitkenar == 0) //Blok'un en alt satiri ile kontrol edilen satir arasindaki iliski kontrolu
                                {
                                    if (tetris[i][oyundeger + j] == 'x' && oyunblok[k][l] == 'x') //İkisi de x ise bir ust satirdaki bosluga yerlestirme yapilmalidir
                                    {
                                        exitkenar = 1;
                                        yerlesmekenar = i-1; //Bir ust satiri aliriz
                                    }
                                    l += 1;
                                    j += 1;
                                }
                                j = 0;
                                l = 0;
                                if (i>1 && satir>1) //2. satirdan itibaren kontrol yapilacak, oyun blok'un satir sayisi en az 2 ise
                                {
                                    while (j < sutun && exitkenar == 0) //Elimizdeki tetris satiri ile blok'un en alttan bir ust satirindaki iliski kontrolu
                                    {
                                        if (tetris[i][oyundeger + j] == 'x' && oyunblok[k-1][l] == 'x') //Eger elimizdeki satirda x var ve ayni zamanda hemen ustundeki blok bolumunde x varsa blok bu satirdan itibaren yerlesme yapar
                                        {
                                            exitkenar = 1;
                                            yerlesmekenar = i;
                                        }
                                        l += 1;
                                        j += 1;
                                    }
                                }
                                j = 0;
                                l = 0;
                                if(i>2 && satir>2) //3. satirdan itibaren kontrol yapilacak, oyun blok'un satir sayisi en az 3 ise
                                {
                                    while (j < sutun && exitkenar == 0) //Elimizdeki tetris satiri ile blok'un en alttan iki ust satirindaki iliski kontrolu
                                    {
                                        if (tetris[i][oyundeger + j] == 'x' && oyunblok[k-2][l] == 'x') //Eger elimizdeki satirda x var ve ayni zamanda hemen iki ustundeki blok bolumunde x varsa blok bu satirin hemen asagisindan itibaren yerlesme yapar
                                        {
                                            exitkenar = 1;
                                            yerlesmekenar = i+1;
                                        }
                                        l += 1;
                                        j += 1;
                                    }
                                }
                                i += 1; //Dongu sonsuzlugunu onlemek icin her dongu sonu i, 1 artar
                            }
                            if ((yerlesmekenar - satir + 1) <= 0) //Blok'un en ust noktasinin tetrisin en ust noktasina gelip gelmediginin kontrolu
                            {
                                k = satir-1;
                                i = yerlesmekenar;
                                while (i >= 0) //0 indisine kadar (0 dahil) yerlestirme islemi yapilir. Tetrisin bitmis halini elde etmek icin
                                {
                                    l = 0;
                                    for (j = oyundeger; j < oyundeger+sutun; j++)
                                    {
                                        if(oyunblok[k][l] == 'x') //Eger x varsa degisim yapilir, x olmayan noktada degisim yapilmaz
                                        {
                                            tetris[i][j] = oyunblok[k][l]; //Tetriste elde edilen noktalari blok'un verileri ile degistirme
                                        }
                                        l += 1;
                                    }
                                    k -= 1;
                                    i -= 1;
                                }
                                printf("\nOnceki hali:\n"); //Tetrisin onceki halini yazdirma
                                for (i = 0; i < kenar; i++)
                                {
                                    for (j = 0; j < taban; j++)
                                    {
                                        printf("%c", tetrisyedek[i][j]);
                                    }
                                    printf("\n");
                                }
                                printf("\nSimdiki hali:\n"); //Tetrisin simdiki (bitmis) halini yazdirma
                                for (i = 0; i < kenar; i++)
                                {
                                    for (j = 0; j < taban; j++)
                                    {
                                        printf("%c", tetris[i][j]);
                                    }
                                    printf("\n");
                                }
                                if (puan > yuksekskor) //Elimizdeki puan en yuksek skoru gecip gecmediginin kontrolu
                                {
                                    yuksekskor = puan; //Geciyorsa en yuksek skoru elimizdeki puan yapma
                                }
                                printf("\nPuan Durumu: %d\nEn Yuksek Skor: %d\n", puan, yuksekskor); //Puan durumunu ve en yuksek skoru yazdirma
                                printf("\nOyun bitti. Blogun en ust noktasi Tetrisin en ust noktasina ulasti.\n"); //Kontrol doğru geldiyse oyun bitmis demektir
                                exitoyun = 1;
                                exitoyunici = 1;
                                blokexit = 1;
                            }
                            if (exitoyun == 0) //Gelmediyse oyun devam eder
                            {
                                k = satir-1;
                                for (i = yerlesmekenar; i > yerlesmekenar-satir; i--)
                                {
                                    l = 0;
                                    for (j = oyundeger; j < oyundeger+sutun; j++)
                                    {
                                        if(oyunblok[k][l] == 'x') //Eger x varsa degisim yapilir, x olmayan noktada degisim yapilmaz
                                        {
                                            tetris[i][j] = oyunblok[k][l]; //Tetriste elde edilen noktalari blok'un verileri ile degistirme
                                        }
                                        l += 1;
                                    }
                                    k -= 1;
                                }
                                for (i = kenar-2; i >= 0; i--)
                                {
                                    bayrak = 0;
                                    j=0;
                                    while (j<taban && bayrak == 0) //Herhangi bir satirinin tamaminin x olup olmadiginin kontrolü
                                    {
                                        if (tetris[i][j] != 'x')
                                        {
                                            bayrak = 1; //x olmayan deger varsa bayrak 1 olur ve dongu biter
                                        }
                                        j+=1;
                                    }
                                    if (bayrak == 0) //Bayrak 0 ise tum satirin x oldugu bir yer var demektir
                                    {
                                        puan += (taban*100)/(kenar-1);
                                        for (k = i-1; k >= 0; k--)
                                        {
                                            for (l = 0; l < taban; l++)
                                            {
                                                tetris[k+1][l] = tetris[k][l]; //En ust satir haric elimizdeki satirin ustundeki tum satirlari bir asagi kaydırma
                                            }
                                        }
                                        for (l = 0; l < taban; l++)
                                        {
                                            tetris[0][l] = '_'; //En ust satiri alt cizgi ile doldurma
                                        }
                                        i += 1; //Hemen ustteki satirin da tamaminin x olma ihtimaline karsi i'yi 1 artirip aynı satiri yeni degerler ile tekrar kontrol ediyoruz
                                    }
                                }       
                                printf("\nOnceki hali:\n"); //Tetrisin onceki halini yazdirma
                                for (i = 0; i < kenar; i++)
                                {
                                    for (j = 0; j < taban; j++)
                                    {
                                        printf("%c", tetrisyedek[i][j]);
                                    }
                                    printf("\n");
                                }
                                printf("\nSimdiki hali:\n"); //Tetrisin simdiki halini yazdirma
                                for (i = 0; i < kenar; i++)
                                {
                                    for (j = 0; j < taban; j++)
                                    {
                                        printf("%c", tetris[i][j]);
                                    }
                                    printf("\n");
                                }
                                if (puan > yuksekskor) //Elimizdeki puan en yuksek skoru gecip gecmediginin kontrolu
                                {
                                    yuksekskor = puan; //Geciyorsa en yuksek skoru elimizdeki puan yapma
                                }
                                printf("\nPuan Durumu: %d\nEn Yuksek Skor: %d\n", puan, yuksekskor); //Puan durumunu ve en yuksek skoru yazdirma
                                for (i = 0; i < kenar; i++)
                                {
                                    for (j = 0; j < taban; j++)
                                    {
                                        tetrisyedek[i][j] = tetris[i][j]; //yedek tetris'in degerlerini elimizdeki tetris ile guncelleme
                                    }
                                }
                                blokexit = 1; //Rastgele blok verilmesi icin donguden cikmak gerekir, o yuzden blokexit'i 1 yapariz
                            }
                        }
                        else
                        {
                            printf("\nLutfen gecerli bir deger giriniz.\n");
                        }
                    }
                    blokexit = 0; //Donguden cikilinca blokexit 1 oldugu icin tekrar 0 yapmamiz gerekir. Yoksa oyun bolumune bir daha girilemez
                }
            }
        }
        else if (menudeger == 2) //Skor menusune giris
        {
            while(exitskor == 0)
            {
                printf("\nEn yuksek skor:\t%d\n", yuksekskor);
                printf("\n1 . Ana Menuye Donus\n");
                printf("\nYapmak istediginiz eylemin basindaki sayiyi giriniz: ");
                scanf("%d", &skormenudeger); //Skor menusunden cikmak icin deger alma
                if (skormenudeger == 1)
                {
                    exitskor = 1;
                }
                else
                {
                    printf("\nLutfen gecerli bir deger giriniz.\n");
                }
            }
        }
        else if (menudeger == 3) //Kurallar menusune giris
        {
            while (exitkurallar == 0)
            {
                printf("\nCikis yapmak icin 0 yaziniz.\nBlogu saat yonunde dondurmek icin dondurulme sayisinin negatifini yaziniz. Ornegin -2, iki kez saat yonunde dondurme yapar.\nBlokları yerlestirmek icin 1 ile taban degeri arasinda bir deger giriniz.\nPuan her satir tamamlanmasinda elde edilir. Eklenecek puan tetrisin sutun sayisinin 100 ile carpilip tetrisin satir sayisina bolunmesiyle elde edilir.\nCikis yapilmasi durumunda en yuksek skor bilgisi sifirlanacaktir.\nHerhangi bir x degeri en ust noktaya ulastiginda oyun biter.\n");
                printf("\n1 . Ana Menuye Donus\n");
                printf("\nYapmak istediginiz eylemin basindaki sayiyi giriniz: ");
                scanf("%d", &kurallarmenudeger); //Kurallar menusunden cikmak icin deger alma
                if (kurallarmenudeger == 1)
                {
                    exitkurallar = 1;
                }
                else
                {
                    printf("\nLutfen gecerli bir deger giriniz.\n");
                }
            }
        }
        else if (menudeger == 4) //Cikis mi Kontrolu
        {
            exitmenu = 1; //While dongusunu kırıp ana menuden cikmak icin exitmenu = 1 atamasi
        }
        else
        {
            printf("\nLutfen gecerli bir deger giriniz.\n");
        }
    }
    printf("\nTetris oyunu sonlandırıldı\n");
    return 0; 
}