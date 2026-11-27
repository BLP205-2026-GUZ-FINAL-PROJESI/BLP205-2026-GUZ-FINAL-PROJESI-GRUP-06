#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <sstream>

using namespace std;

// MODUL 1: Bagli Listeler ve Dosya Islemleri

struct Kitap {
    int id;
    string ad;
    string yazar;
    int sayfa;
    Kitap* prev;
    Kitap* next;
};

class KitapListesi {
private:
    Kitap* head;
    Kitap* tail;
    int adet;

    bool idVarMi(int id) const {
        Kitap* gecici = head;
        while (gecici != NULL) {
            if (gecici->id == id) return true;
            gecici = gecici->next;
        }
        return false;
    }

    Kitap* idBul(int id) const {
        Kitap* gecici = head;
        while (gecici != NULL) {
            if (gecici->id == id) return gecici;
            gecici = gecici->next;
        }
        return NULL;
    }

public:
    KitapListesi() : head(NULL), tail(NULL), adet(0) {}

    ~KitapListesi() {
        temizle();
    }

    bool bosMu() const {
        return head == NULL;
    }

    int kitapSayisi() const {
        return adet;
    }

    bool basaEkle(int id, const string& ad, const string& yazar, int sayfa) {
        if (idVarMi(id) || sayfa <= 0) return false;

        Kitap* yeni = new Kitap;
        yeni->id = id;
        yeni->ad = ad;
        yeni->yazar = yazar;
        yeni->sayfa = sayfa;
        yeni->prev = NULL;
        yeni->next = head;

        if (head != NULL) head->prev = yeni;
        else tail = yeni;

        head = yeni;
        adet++;
        return true;
    }

    bool sonaEkle(int id, const string& ad, const string& yazar, int sayfa) {
        if (idVarMi(id) || sayfa <= 0) return false;

        Kitap* yeni = new Kitap;
        yeni->id = id;
        yeni->ad = ad;
        yeni->yazar = yazar;
        yeni->sayfa = sayfa;
        yeni->next = NULL;
        yeni->prev = tail;

        if (tail != NULL) tail->next = yeni;
        else head = yeni;

        tail = yeni;
        adet++;
        return true;
    }

    // Verilen hedef ID'li kitaptan once ekler.
    bool arayaEkle(int hedefID, int id, const string& ad,
                   const string& yazar, int sayfa) {
        if (idVarMi(id) || sayfa <= 0) return false;

        Kitap* hedef = idBul(hedefID);
        if (hedef == NULL) return false;

        if (hedef == head) return basaEkle(id, ad, yazar, sayfa);

        Kitap* yeni = new Kitap;
        yeni->id = id;
        yeni->ad = ad;
        yeni->yazar = yazar;
        yeni->sayfa = sayfa;

        yeni->next = hedef;
        yeni->prev = hedef->prev;
        hedef->prev->next = yeni;
        hedef->prev = yeni;

        adet++;
        return true;
    }

    bool sil(int id) {
        Kitap* silinecek = idBul(id);
        if (silinecek == NULL) return false;

        if (silinecek->prev != NULL)
            silinecek->prev->next = silinecek->next;
        else
            head = silinecek->next;

        if (silinecek->next != NULL)
            silinecek->next->prev = silinecek->prev;
        else
            tail = silinecek->prev;

        delete silinecek;
        adet--;
        return true;
    }

    void ileriListele() const {
        if (bosMu()) {
            cout << "Kitap listesi bos.\n";
            return;
        }

        cout << "\n--- Kitaplar (Bastan Sona) ---\n";
        Kitap* gecici = head;
        while (gecici != NULL) {
            cout << "ID: " << gecici->id
                 << " | Ad: " << gecici->ad
                 << " | Yazar: " << gecici->yazar
                 << " | Sayfa: " << gecici->sayfa << "\n";
            gecici = gecici->next;
        }
    }

    void geriListele() const {
        if (bosMu()) {
            cout << "Kitap listesi bos.\n";
            return;
        }

        cout << "\n--- Kitaplar (Sondan Basa) ---\n";
        Kitap* gecici = tail;
        while (gecici != NULL) {
            cout << "ID: " << gecici->id
                 << " | Ad: " << gecici->ad
                 << " | Yazar: " << gecici->yazar
                 << " | Sayfa: " << gecici->sayfa << "\n";
            gecici = gecici->prev;
        }
    }

    void analizEt(int esik) const {
        if (bosMu()) {
            cout << "Analiz yapilamiyor: Kitap listesi bos.\n";
            return;
        }

        int toplamSayfa = 0;
        Kitap* enAz = head;
        Kitap* enCok = head;

        for (Kitap* p = head; p != NULL; p = p->next) {
            toplamSayfa += p->sayfa;
            if (p->sayfa < enAz->sayfa) enAz = p;
            if (p->sayfa > enCok->sayfa) enCok = p;
        }

        cout << "\n--- Katalog Analizi ---\n";
        cout << "Toplam kitap sayisi: " << adet << "\n";
        cout << "Toplam sayfa sayisi: " << toplamSayfa << "\n";
        cout << "Ortalama sayfa sayisi: "
             << static_cast<double>(toplamSayfa) / adet << "\n";
        cout << "En az sayfali kitap: " << enAz->ad
             << " (" << enAz->sayfa << " sayfa)\n";
        cout << "En cok sayfali kitap: " << enCok->ad
             << " (" << enCok->sayfa << " sayfa)\n";

        cout << "Sayfa sayisi " << esik << " degerinden buyuk kitaplar:\n";
        bool bulundu = false;
        for (Kitap* p = head; p != NULL; p = p->next) {
            if (p->sayfa > esik) {
                cout << p->id << " - " << p->ad
                     << " (" << p->sayfa << " sayfa)\n";
                bulundu = true;
            }
        }
        if (!bulundu) cout << "Esigi asan kitap yok.\n";
    }

    bool dosyayaYaz(const string& dosyaAdi) const {
        ofstream dosya(dosyaAdi.c_str());
        if (!dosya.is_open()) return false;

        for (Kitap* p = head; p != NULL; p = p->next) {
            // Ayirac olarak | kullanilir. Alanlarda | karakteri kullanilmamalidir.
            dosya << p->id << "|" << p->ad << "|"
                  << p->yazar << "|" << p->sayfa << "\n";
        }

        dosya.close();
        return true;
    }

    bool dosyadanOkuVeGoster(const string& dosyaAdi) const {
        ifstream dosya(dosyaAdi.c_str());
        if (!dosya.is_open()) return false;

        cout << "\n--- Dosyadan Okunan Kitaplar ---\n";
        string satir;
        bool kayitVar = false;

        while (getline(dosya, satir)) {
            if (satir.empty()) continue;

            stringstream ss(satir);
            string idMetin, ad, yazar, sayfaMetin;

            if (getline(ss, idMetin, '|') &&
                getline(ss, ad, '|') &&
                getline(ss, yazar, '|') &&
                getline(ss, sayfaMetin)) {
                cout << "ID: " << idMetin
                     << " | Ad: " << ad
                     << " | Yazar: " << yazar
                     << " | Sayfa: " << sayfaMetin << "\n";
                kayitVar = true;
            }
        }

        if (!kayitVar) cout << "Dosyada kayit bulunamadi.\n";
        dosya.close();
        return true;
    }

    void temizle() {
        Kitap* gecici = head;
        while (gecici != NULL) {
            Kitap* silinecek = gecici;
            gecici = gecici->next;
            delete silinecek;
        }
        head = NULL;
        tail = NULL;
        adet = 0;
    }
};

// Tek yonlu dairesel bagli liste: Son dugum tekrar ilk dugume baglanir.
struct Duyuru {
    string metin;
    Duyuru* next;
};

class DuyuruListesi {
private:
    Duyuru* tail;

public:
    DuyuruListesi() : tail(NULL) {}

    ~DuyuruListesi() {
        temizle();
    }

    bool bosMu() const {
        return tail == NULL;
    }

    void ekle(const string& metin) {
        Duyuru* yeni = new Duyuru;
        yeni->metin = metin;

        if (tail == NULL) {
            tail = yeni;
            yeni->next = yeni;
        } else {
            yeni->next = tail->next; // Yeni dugum ilk dugumu gosterir.
            tail->next = yeni;
            tail = yeni;
        }
    }

    void listeleBirTur() const {
        if (bosMu()) {
            cout << "Duyuru listesi bos.\n";
            return;
        }

        cout << "\n--- Duyurular (Bir Tam Tur) ---\n";
        Duyuru* ilk = tail->next;
        Duyuru* gecici = ilk;

        do {
            cout << "- " << gecici->metin << "\n";
            gecici = gecici->next;
        } while (gecici != ilk);
    }

    void temizle() {
        if (tail == NULL) return;

        Duyuru* ilk = tail->next;
        tail->next = NULL; // Dairesel baglantiyi kirarak normal listeye cevir.

        while (ilk != NULL) {
            Duyuru* silinecek = ilk;
            ilk = ilk->next;
            delete silinecek;
        }

        tail = NULL;
    }
};

// Konsoldan sayisal deger okumak icin yardimci fonksiyon.
int tamSayiOku(const string& mesaj) {
    int deger;
    while (true) {
        cout << mesaj;
        if (cin >> deger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        }
        cout << "Hatali giris. Lutfen tam sayi girin.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string metinOku(const string& mesaj) {
    string deger;
    cout << mesaj;
    getline(cin, deger);
    return deger;
}

void kitapBilgisiAl(int& id, string& ad, string& yazar, int& sayfa) {
    id = tamSayiOku("Kitap ID: ");
    ad = metinOku("Kitap adi: ");
    yazar = metinOku("Yazar adi: ");
    sayfa = tamSayiOku("Sayfa sayisi: ");
}

void modul1Menusu(KitapListesi& kitaplar, DuyuruListesi& duyurular) {
    int secim;

    do {
        cout << "\n========== MODUL 1: BAGLI LISTELER VE DOSYA ==========\n";
        cout << "1. Kitap basa ekle\n";
        cout << "2. Kitap sona ekle\n";
        cout << "3. Belirtilen kitap ID'sinden once araya ekle\n";
        cout << "4. Kitap ID'ye gore sil\n";
        cout << "5. Kitaplari bastan sona listele\n";
        cout << "6. Kitaplari sondan basa listele\n";
        cout << "7. Katalog analizi yap\n";
        cout << "8. Duyuru ekle\n";
        cout << "9. Duyurulari bir tam tur listele\n";
        cout << "10. Katalogu dosyaya yaz\n";
        cout << "11. Dosyadan katalogu oku ve goster\n";
        cout << "0. Ana menuye don\n";

        secim = tamSayiOku("Seciminiz: ");

        int id, sayfa, hedefID;
        string ad, yazar, duyuru;

        switch (secim) {
        case 1:
            kitapBilgisiAl(id, ad, yazar, sayfa);
            if (kitaplar.basaEkle(id, ad, yazar, sayfa))
                cout << "Kitap basa eklendi.\n";
            else
                cout << "Kitap eklenemedi. ID tekrarli veya sayfa sayisi gecersiz.\n";
            break;

        case 2:
            kitapBilgisiAl(id, ad, yazar, sayfa);
            if (kitaplar.sonaEkle(id, ad, yazar, sayfa))
                cout << "Kitap sona eklendi.\n";
            else
                cout << "Kitap eklenemedi. ID tekrarli veya sayfa sayisi gecersiz.\n";
            break;

        case 3:
            hedefID = tamSayiOku("Hangi kitap ID'sinden once eklensin? ");
            cout << "Eklenecek kitabin bilgileri:\n";
            kitapBilgisiAl(id, ad, yazar, sayfa);
            if (kitaplar.arayaEkle(hedefID, id, ad, yazar, sayfa))
                cout << "Kitap hedef kayittan once eklendi.\n";
            else
                cout << "Ekleme basarisiz. Hedef ID bulunamamis, ID tekrarli veya sayfa gecersiz.\n";
            break;

        case 4:
            id = tamSayiOku("Silinecek kitap ID: ");
            if (kitaplar.sil(id))
                cout << "Kitap silindi.\n";
            else
                cout << "Bu ID ile kitap bulunamadi.\n";
            break;

        case 5:
            kitaplar.ileriListele();
            break;

        case 6:
            kitaplar.geriListele();
            break;

        case 7:
            sayfa = tamSayiOku("Sayfa esigi: ");
            kitaplar.analizEt(sayfa);
            break;

        case 8:
            duyuru = metinOku("Duyuru metni: ");
            if (!duyuru.empty()) {
                duyurular.ekle(duyuru);
                cout << "Duyuru eklendi.\n";
            } else {
                cout << "Bos duyuru eklenmedi.\n";
            }
            break;

        case 9:
            duyurular.listeleBirTur();
            break;

        case 10:
            if (kitaplar.dosyayaYaz("kitaplar.txt"))
                cout << "Katalog kitaplar.txt dosyasina yazildi.\n";
            else
                cout << "Dosya acilamadi. Yazma islemi basarisiz.\n";
            break;

        case 11:
            if (!kitaplar.dosyadanOkuVeGoster("kitaplar.txt"))
                cout << "kitaplar.txt dosyasi acilamadi. Once dosyaya yazma islemini deneyin.\n";
            break;

        case 0:
            cout << "Ana menuye donuluyor...\n";
            break;

        default:
            cout << "Gecersiz secim. Tekrar deneyin.\n";
        }

    } while (secim != 0);
}

int main() {
    KitapListesi kitaplar;
    DuyuruListesi duyurular;

    // Test icin ornek kitap kayitlari.
    kitaplar.sonaEkle(101, "Suc ve Ceza", "Dostoyevski", 687);
    kitaplar.sonaEkle(102, "Kucuk Prens", "Antoine de Saint-Exupery", 96);
    kitaplar.sonaEkle(103, "Simyaci", "Paulo Coelho", 184);

    // Test icin ornek duyurular.
    duyurular.ekle("Kutuphane hafta ici 09:00-18:00 saatleri arasinda aciktir.");
    duyurular.ekle("Yeni kitaplar katalog sistemine eklenmistir.");

    cout << "Ornek kitap ve duyuru kayitlari yuklendi.\n";
    modul1Menusu(kitaplar, duyurular);

    // Nesneler program bitince destructor ile dinamik bellegi temizler.
    cout << "Program sonlandirildi.\n";
    return 0;
}
//