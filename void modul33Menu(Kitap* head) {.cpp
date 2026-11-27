void modul3Menu(Kitap* head) {
    int secim = -1;

    while (secim != 0) {
        cout << "\n[MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI]" << endl;
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)" << endl;
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        cout << "Alt Seciminiz: ";
        cin >> secim;

        if (secim == 0) break;

        // Bos liste kontrolu
        int n = kitapSayisiniBul(head);
        if (n == 0) {
            cout << "[UYARI] Kitap listesi bos! Siralama veya arama yapilamaz." << endl;
            continue;
        }

        if (secim == 1) {
            // Iki algoritma icin iki ayri kopya dizi olusturuyoruz
            Kitap* dizi1 = new Kitap[n];
            Kitap* dizi2 = new Kitap[n];
            listeyiDiziyeAktar(head, dizi1);
            listeyiDiziyeAktar(head, dizi2);

            int bKars = 0, bTakas = 0;
            bubbleSort(dizi1, n, bKars, bTakas);

            int iKars = 0, iKaydirma = 0;
            insertionSort(dizi2, n, iKars, iKaydirma);

            cout << "\n--- Sayfa Sayisina Gore Sirali Kitaplar ---" << endl;
            diziyiYazdir(dizi1, n);

            cout << "\n--- Performans Raporu ---" << endl;
            cout << "Bubble Sort    -> Karsilastirma: " << bKars << " | Takas: " << bTakas << endl;
            cout << "Insertion Sort -> Karsilastirma: " << iKars << " | Kaydirma: " << iKaydirma << endl;

            // Bellegi temizle!
            delete[] dizi1;
            delete[] dizi2;
        }
        else if (secim == 2) {
            Kitap* dizi = new Kitap[n];
            listeyiDiziyeAktar(head, dizi);

            int qKars = 0, qTakas = 0;
            quickSort(dizi, 0, n - 1, qKars, qTakas);

            cout << "\n--- Quick Sort (ID'ye Gore Sirali) ---" << endl;
            diziyiYazdir(dizi, n);
            cout << "Quick Sort -> Karsilastirma: " << qKars << " | Takas: " << qTakas << endl;

            int arananID;
            cout << "\nAramak istediginiz Kitap ID: ";
            cin >> arananID;

            int adim = 0;
            int sonuc = binarySearch(dizi, n, arananID, adim);

            if (sonuc != -1) {
                cout << "[BULUNDU] " << adim << " adimda bulundu -> "
                     << dizi[sonuc].ad << " (" << dizi[sonuc].yazar << ", "
                     << dizi[sonuc].sayfaSayisi << " sayfa)" << endl;
            } else {
                cout << "[BULUNAMADI] ID " << arananID << " katalogda yok. (Arama adimi: " << adim << ")" << endl;
            }

            // Bellegi temizle!
            delete[] dizi;
        }
        else {
            cout << "[HATA] Gecersiz secim! Lutfen 0, 1 veya 2 giriniz." << endl;
        }
    }
}