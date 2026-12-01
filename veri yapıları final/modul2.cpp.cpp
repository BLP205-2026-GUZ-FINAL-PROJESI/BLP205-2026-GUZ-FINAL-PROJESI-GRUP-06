
#include <iostream>  // Konsol ekranina veri yazmak ve kullanicidan veri almak icin kullanilir.
#include <string>    // Metin turundeki verileri saklamak icin kullanilir.
#include <limits>    // Giris satirini temizlemek icin sayisal sinirlari kullanir.
#include "modul2.h"  // Modul 2 menu fonksiyonunun bildirimini icerir.

using namespace std;

// Stack icin dugum yapisi
struct StackNode {
    string islem;    // Yiginda saklanacak islem aciklamasini tutar.
    StackNode* next; // Bir sonraki dugumun adresini tutar.

    // Yeni bir Stack dugumu olusturur.
    StackNode(string veri) {
        islem = veri;   // Gelen islem aciklamasini dugume aktarir.
        next = nullptr; // Yeni dugumun sonraki baglantisini bos yapar.
    }
};

// Queue icin dugum yapisi
struct QueueNode {
    int ogrenciNo;     // Ogrencinin numarasini saklar.
    string adSoyad;    // Ogrencinin adini ve soyadini saklar.
    string kitapAdi;   // Ogrencinin istedigi kitabin adini saklar.
    QueueNode* next;   // Kuyruktaki sonraki dugumun adresini tutar.

    // Yeni bir Queue dugumu olusturur.
    QueueNode(int no, string ad, string kitap) {
        ogrenciNo = no; // Ogrenci numarasini dugume aktarir.
        adSoyad = ad;   // Ogrenci adini ve soyadini dugume aktarir.
        kitapAdi = kitap; // Kitap adini dugume aktarir.
        next = nullptr; // Yeni dugumun sonraki baglantisini bos yapar.
    }
};

// Stack veri yapisi
struct Stack {
    StackNode* top; // Yiginin en ustundeki dugumun adresini tutar.

    // Bos bir yigin olusturur.
    Stack() {
        top = nullptr; // Yiginin baslangicta bos oldugunu belirtir.
    }

    // Yeni bir kaydi yigina ekler.
    void push(string veri) {
        StackNode* yeni = new StackNode(veri); // Yeni bir dugum icin bellek ayirir.

        yeni->next = top; // Yeni dugumu onceki en ust dugume baglar.
        top = yeni;       // Yeni dugumu yiginin en ustune getirir.

        cout << "Kayit eklendi.\n"; // Kaydin eklendigini bildirir.
    }

    // Yiginin en ustundeki kaydi cikarir.
    void pop() {
        if (top == nullptr) { // Yiginin bos olup olmadigini kontrol eder.
            cout << "Yigin bos.\n"; // Yigin bossa kullaniciya bilgi verir.
            return; // Fonksiyondan cikar.
        }

        StackNode* silinecek = top; // Silinecek en ust dugumun adresini tutar.

        cout << "Cikarilan kayit: "
             << top->islem << endl; // Cikarilacak kaydi ekrana yazdirir.

        top = top->next; // Yiginin en ustunu bir sonraki dugume tasir.
        delete silinecek; // Cikarilan dugumun bellegini serbest birakir.
    }

    // Yiginin en ustundeki kaydi silmeden gosterir.
    void peek() {
        if (top == nullptr) { // Yiginin bos olup olmadigini kontrol eder.
            cout << "Yigin bos.\n"; // Yigin bossa kullaniciya bilgi verir.
            return; // Fonksiyondan cikar.
        }

        cout << "En ustteki kayit: "
             << top->islem << endl; // En ustteki kaydi ekrana yazdirir.
    }

    // Yigindaki tum kayitlari en ustten baslayarak listeler.
    void listele() {
        if (top == nullptr) { // Yiginin bos olup olmadigini kontrol eder.
            cout << "Yigin bos.\n"; // Yigin bossa kullaniciya bilgi verir.
            return; // Fonksiyondan cikar.
        }

        StackNode* gecici = top; // Listeleme icin yiginin baslangicini tutar.

        cout << "\n--- ISLEM GECMISI ---\n"; // Liste basligini yazdirir.

        while (gecici != nullptr) { // Son dugume ulasilana kadar devam eder.
            cout << gecici->islem << endl; // Mevcut dugumdeki islemi yazdirir.
            gecici = gecici->next; // Sonraki dugume ilerler.
        }
    }

    // Yiginda kalan tum dugumlerin bellegini temizler.
    void temizle() {
        while (top != nullptr) { // Yigin bosalana kadar devam eder.
            StackNode* silinecek = top; // Silinecek dugumun adresini tutar.
            top = top->next; // Yiginin ustunu sonraki dugume tasir.
            delete silinecek; // Silinen dugumun bellegini serbest birakir.
        }
    }

    // Yigin nesnesi silinirken bellegin temizlenmesini saglar.
    ~Stack() {
        temizle(); // Yiginda kalan dugumleri siler.
    }
};

// Queue veri yapisi
struct Queue {
    QueueNode* front; // Kuyrugun ilk dugumunun adresini tutar.
    QueueNode* rear;  // Kuyrugun son dugumunun adresini tutar.

    // Bos bir kuyruk olusturur.
    Queue() {
        front = nullptr; // Kuyrugun baslangicta bos oldugunu belirtir.
        rear = nullptr;  // Kuyrugun baslangicta son dugumunun olmadigini belirtir.
    }

    // Yeni bir ogrenciyi kuyrugun sonuna ekler.
    void enqueue(int no, string ad, string kitap) {
        QueueNode* yeni = new QueueNode(no, ad, kitap); // Yeni ogrenci icin dugum olusturur.

        if (rear == nullptr) { // Kuyrugun bos olup olmadigini kontrol eder.
            front = yeni; // Yeni dugumu kuyrugun ilk dugumu yapar.
            rear = yeni;  // Yeni dugumu kuyrugun son dugumu yapar.
        }
        else {
            rear->next = yeni; // Yeni dugumu onceki son dugume baglar.
            rear = yeni;       // Yeni dugumu kuyrugun sonuna getirir.
        }

        cout << "Ogrenci kuyruga eklendi.\n"; // Ekleme islemini bildirir.
    }

    // Kuyrugun basindaki ogrenciye hizmet vererek kaydini cikarir.
    void dequeue() {
        if (front == nullptr) { // Kuyrugun bos olup olmadigini kontrol eder.
            cout << "Kuyruk bos.\n"; // Kuyruk bossa kullaniciya bilgi verir.
            return; // Fonksiyondan cikar.
        }

        QueueNode* silinecek = front; // Cikarilacak ilk dugumun adresini tutar.

        cout << "Hizmet verilen ogrenci: "
             << front->adSoyad << endl; // Siradaki ogrencinin adini yazdirir.

        cout << "Talep edilen kitap: "
             << front->kitapAdi << endl; // Ogrencinin istedigi kitabi yazdirir.

        front = front->next; // Kuyrugun basini sonraki ogrenciye tasir.

        // Son ogrenci cikarildiysa kuyrugun sonunu da bos yapar.
        if (front == nullptr) {
            rear = nullptr; // Kuyrugun artik bos oldugunu belirtir.
        }

        delete silinecek; // Cikarilan ogrencinin bellegini serbest birakir.
    }

    // Kuyrukta bekleyen ogrencileri FIFO sirasiyla listeler.
    void listele() {
        if (front == nullptr) { // Kuyrugun bos olup olmadigini kontrol eder.
            cout << "Kuyruk bos.\n"; // Kuyruk bossa kullaniciya bilgi verir.
            return; // Fonksiyondan cikar.
        }

        QueueNode* gecici = front; // Listeleme icin kuyrugun baslangicini tutar.

        cout << "\n--- ODUNC KITAP BEKLEYEN OGRENCILER ---\n"; // Liste basligini yazdirir.

        while (gecici != nullptr) { // Son dugume ulasilana kadar devam eder.
            cout << "Ogrenci No: "
                 << gecici->ogrenciNo << endl; // Ogrenci numarasini yazdirir.

            cout << "Ad Soyad: "
                 << gecici->adSoyad << endl; // Ogrencinin adini ve soyadini yazdirir.

            cout << "Kitap: "
                 << gecici->kitapAdi << endl; // Talep edilen kitabin adini yazdirir.

            cout << "-------------------------\n"; // Kayitlar arasina ayirici koyar.

            gecici = gecici->next; // Sonraki ogrenciye ilerler.
        }
    }

    // Kuyrukta kalan tum dugumlerin bellegini temizler.
    void temizle() {
        while (front != nullptr) { // Kuyruk bosalana kadar devam eder.
            QueueNode* silinecek = front; // Silinecek dugumun adresini tutar.
            front = front->next; // Kuyrugun basini sonraki dugume tasir.
            delete silinecek; // Silinen dugumun bellegini serbest birakir.
        }

        rear = nullptr; // Kuyruk tamamen bosaldigi icin son dugumu sifirlar.
    }

    // Kuyruk nesnesi silinirken bellegin temizlenmesini saglar.
    ~Queue() {
        temizle(); // Kuyrukta kalan dugumleri siler.
    }
};

// MODUL 2 MENUSU
void modul2Menu() {
    Stack stack; // Islem gecmisini tutacak yigin nesnesini olusturur.
    Queue queue; // Odunc bekleyen ogrencileri tutacak kuyruk nesnesini olusturur.

    int secim = -1; // Menu secimini baslangicta gecersiz bir degerle baslatir.

    do {
        cout << "\n--- MODUL 2: STACK VE QUEUE ---\n"; // Modul basligini yazdirir.
        cout << "1. Islem gecmisine kayit ekle\n"; // Stack'e kayit ekleme secenegini gosterir.
        cout << "2. Odunc sirasina ogrenci ekle\n"; // Queue'ya ogrenci ekleme secenegini gosterir.
        cout << "3. Siradaki ogrenciye hizmet ver\n"; // Kuyruktan ogrenci cikarma secenegini gosterir.
        cout << "4. Bekleyen ogrencileri listele\n"; // Kuyrugu listeleme secenegini gosterir.
        cout << "5. Islem gecmisini listele\n"; // Stack'i listeleme secenegini gosterir.
        cout << "6. Son yapilan islemi goster\n"; // Stack'in en ustunu gosterme secenegini gosterir.
        cout << "7. Son yapilan islemi cikar\n"; // Stack'in en ustunu cikarma secenegini gosterir.
        cout << "0. Ana menuye don\n"; // Modulden cikis secenegini gosterir.
        cout << "Seciminiz: "; // Kullanicidan menu secimi ister.

        // Menu seciminin sayisal olup olmadigini kontrol eder.
        if (!(cin >> secim)) {
            cin.clear(); // Giris akisindaki hata durumunu temizler.
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Hatali giris satirini temizler.

            cout << "Lutfen sayi giriniz.\n"; // Kullaniciya hatali giris uyarisi verir.

            secim = -1; // Menu dongusunun devam etmesini saglar.
            continue; // Menu secimini yeniden istemek icin dongunun basina doner.
        }

        // Sayisal secimden sonra satirda kalan karakterleri temizler.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Secilen menu islemini gerceklestirir.
        switch (secim) {

        case 1: {
            string islem; // Eklenecek islem aciklamasini tutar.

            cout << "Islem aciklamasi: "; // Kullanicidan islem aciklamasi ister.
            getline(cin, islem); // Aciklamayi bosluklarla birlikte okur.

            if (islem.empty()) { // Aciklamanin bos olup olmadigini kontrol eder.
                cout << "Islem aciklamasi bos olamaz.\n"; // Bos aciklama icin uyari verir.
            }
            else {
                stack.push(islem); // Aciklamayi Stack'e ekler.
            }

            break; // Switch blogundan cikar.
        }

        case 2: {
            int no; // Ogrenci numarasini tutar.
            string ad; // Ogrencinin adini ve soyadini tutar.
            string kitap; // Talep edilen kitabin adini tutar.

            cout << "Ogrenci numarasi: "; // Kullanicidan ogrenci numarasi ister.

            // Ogrenci numarasinin sayisal ve pozitif olmasini kontrol eder.
            if (!(cin >> no) || no <= 0) {
                cin.clear(); // Giris akisindaki hata durumunu temizler.
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Hatali giris satirini temizler.

                cout << "Lutfen gecerli bir ogrenci numarasi giriniz.\n"; // Hatali numara icin uyari verir.
                break; // Ogrenci ekleme isleminden cikar.
            }

            // Numara girisinden sonra satirda kalan karakterleri temizler.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Ogrenci ad soyad: "; // Kullanicidan ogrencinin adini ister.
            getline(cin, ad); // Ad ve soyadi bosluklarla birlikte okur.

            cout << "Kitap adi: "; // Kullanicidan talep edilen kitabin adini ister.
            getline(cin, kitap); // Kitap adini bosluklarla birlikte okur.

            // Ad ve kitap alanlarinin bos olup olmadigini kontrol eder.
            if (ad.empty() || kitap.empty()) {
                cout << "Ad soyad ve kitap adi bos olamaz.\n"; // Bos alanlar icin uyari verir.
                break; // Ogrenci ekleme isleminden cikar.
            }

            queue.enqueue(no, ad, kitap); // Ogrenciyi kuyrugun sonuna ekler.
            break; // Switch blogundan cikar.
        }

        case 3:
            queue.dequeue(); // Siradaki ogrenciye hizmet vererek kuyruktan cikarir.
            break; // Switch blogundan cikar.

        case 4:
            queue.listele(); // Bekleyen ogrencileri FIFO sirasiyla listeler.
            break; // Switch blogundan cikar.

        case 5:
            stack.listele(); // Islem gecmisindeki kayitlari listeler.
            break; // Switch blogundan cikar.

        case 6:
            stack.peek(); // Yiginin en ustundeki kaydi gosterir.
            break; // Switch blogundan cikar.

        case 7:
            stack.pop(); // Yiginin en ustundeki kaydi cikarir.
            break; // Switch blogundan cikar.

        case 0:
            cout << "Ana menuye donuluyor.\n"; // Modulden cikis mesajini yazdirir.
            break; // Switch blogundan cikar.

        default:
            cout << "Gecersiz secim!\n"; // Tanimsiz menu secimleri icin uyari verir.
        }

    } while (secim != 0); // Kullanici 0 girene kadar menu dongusunu surdurur.
}
