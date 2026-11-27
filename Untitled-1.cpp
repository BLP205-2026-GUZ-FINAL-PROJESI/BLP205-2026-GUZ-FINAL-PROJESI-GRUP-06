// Yardimci fonksiyon: Bagli listedeki kitap sayisini bulur
int kitapSayisiniBul(Kitap* head) {
    int sayac = 0;
    Kitap* gecici = head;
    while (gecici != nullptr) {
        sayac++;
        gecici = gecici->next;
    }
    return sayac;
}

// Bagli listeyi diziye kopyalar
void listeyiDiziyeAktar(Kitap* head, Kitap* dizi) {
    int i = 0;
    Kitap* gecici = head;
    while (gecici != nullptr) {
        dizi[i] = *gecici; // Kitap verilerini diziye kopyala
        dizi[i].next = nullptr;
        dizi[i].prev = nullptr;
        gecici = gecici->next;
        i++;
    }
}

// Diziyi ekrana yazdiran yardimci fonksiyon
void diziyiYazdir(Kitap* dizi, int n) {
    for (int i = 0; i < n; i++) {
        cout << "ID: " << dizi[i].id
             << " | Ad: " << dizi[i].ad
             << " | Sayfa: " << dizi[i].sayfaSayisi << endl;
    }
}